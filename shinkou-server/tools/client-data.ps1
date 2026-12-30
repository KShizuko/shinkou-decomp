param([Parameter(Mandatory)][string]$Client, [string]$Out = '')
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if (-not $Out) { $Out = Join-Path $repo 'database\client' }
$latin1 = [Text.Encoding]::GetEncoding(28591)

function Get-Text([byte[]]$Bytes, [int]$At, [int]$Size) {
    $end = [Array]::IndexOf($Bytes, [byte]0, $At, $Size)
    $length = $(if ($end -lt 0) { $Size } else { $end - $At })
    return $latin1.GetString($Bytes, $At, $length)
}
function Format-Text([string]$Text) { return "'" + $Text.Replace('\', '\\').Replace("'", "''") + "'" }
function New-Table([string]$Name, [string[]]$Columns) {
    return [pscustomobject]@{ Name = $Name; Columns = $Columns; Rows = (New-Object System.Collections.Generic.List[string]) }
}

function Read-ItemType([byte[]]$Bytes) {
    $size = 204
    $count = [BitConverter]::ToInt32($Bytes, 0)
    if ($Bytes.Length -ne 4 + 4 * $count + $size * $count) { throw "itemtype.dat: $($Bytes.Length) bytes do not hold $count records" }
    $table = New-Table 'cq_itemtype' ('id name req_profession level req_level req_sex req_force req_dex req_health req_soul monopoly weight price id_action attack_max attack_min defense magic_atk_min dodge life mana amount amount_limit ident gem1 gem2 magic1 magic2 magic3 magic_atk_max magic_def atk_range atk_speed'.Split(' '))
    for ($i = 0; $i -lt $count; $i++) {
        $p = 4 + 4 * $count + $size * $i
        $id = [BitConverter]::ToUInt32($Bytes, $p)
        if ($id -ne [BitConverter]::ToUInt32($Bytes, 4 + 4 * $i)) { throw "itemtype.dat: record $i is $id, its index says otherwise" }
        $v = New-Object System.Collections.Generic.List[string]
        $v.Add($id); $v.Add((Format-Text (Get-Text $Bytes ($p + 4) 16)))
        foreach ($o in 20, 21, 22, 23) { $v.Add($Bytes[$p + $o]) }
        foreach ($o in 24, 26, 28, 30) { $v.Add([BitConverter]::ToUInt16($Bytes, $p + $o)) }
        $v.Add($Bytes[$p + 32]); $v.Add([BitConverter]::ToUInt16($Bytes, $p + 34))
        $v.Add([BitConverter]::ToUInt32($Bytes, $p + 36)); $v.Add([BitConverter]::ToUInt32($Bytes, $p + 40))
        foreach ($o in 44, 46) { $v.Add([BitConverter]::ToUInt16($Bytes, $p + $o)) }
        foreach ($o in 48, 50, 52, 54, 56) { $v.Add([BitConverter]::ToInt16($Bytes, $p + $o)) }
        foreach ($o in 58, 60) { $v.Add([BitConverter]::ToUInt16($Bytes, $p + $o)) }
        foreach ($o in 62, 63, 64, 65, 66, 67) { $v.Add($Bytes[$p + $o]) }
        foreach ($o in 68, 70, 72, 74) { $v.Add([BitConverter]::ToUInt16($Bytes, $p + $o)) }
        $table.Rows.Add($v -join ',')
    }
    return $table
}

function Read-MagicType([byte[]]$Bytes) {
    $table = New-Table 'cq_magictype' ('id type sort name crime ground multi target level use_mp power intone_speed percent step_secs range distance status need_prof need_exp need_level use_xp weapon_subtype active_times auto_active floor_attr auto_learn learn_level drop_weapon use_ep weapon_hit use_item next_magic delay_ms'.Split(' '))
    $lineNumber = 0
    foreach ($line in ($latin1.GetString($Bytes) -split "`r?`n")) {
        $lineNumber++
        $f = @($line -split '\s+' | Where-Object { $_ -ne '' })
        if (-not $f.Count) { continue }
        if ($f.Count -ne 48) { throw "MagicType.ini line ${lineNumber}: $($f.Count) columns, 48 expected" }
        $v = New-Object System.Collections.Generic.List[string]
        $v.Add($table.Rows.Count + 1)
        for ($c = 0; $c -lt 32; $c++) {
            if ($c -eq 2) { $v.Add((Format-Text $f[2])); continue }
            if ($f[$c] -notmatch '^-?\d+$') { throw "MagicType.ini line ${lineNumber}: column $c is '$($f[$c])', not a number" }
            $v.Add([int64]$f[$c])
        }
        $table.Rows.Add($v -join ',')
    }
    return $table
}

function Read-LevelExp([byte[]]$Bytes) {
    if ($Bytes.Length % 4) { throw "LevelExp.dat: $($Bytes.Length) bytes are no whole dwords" }
    $phrase = 0xA1, 0xEF, 0xBE, 0xCD, 0xD5, 0xE2, 0xD1, 0xF9, 0xB1, 0xBB, 0xC4, 0xE3, 0xD5, 0xF4, 0xCA, 0xEC, 0xA1, 0xEF
    $table = New-Table 'cq_levexp' @('level', 'exp')
    $last = [int64]0
    for ($i = 0; $i -lt $Bytes.Length / 4; $i++) {
        $key = [int]$phrase[$i % $phrase.Count]; if ($key -gt 127) { $key -= 256 }
        $exp = [int64]([BitConverter]::ToInt32($Bytes, 4 * $i) -bxor $key)
        if ($exp -le $last) { throw "LevelExp.dat: level $($i + 1) needs $exp, not more than the level before ($last)" }
        $last = $exp
        $table.Rows.Add("$($i + 1),$exp")
    }
    return $table
}

function Read-GameMap([byte[]]$Bytes) {
    $table = New-Table 'cq_map' @('id', 'name', 'mapdoc')
    $id = $null; $name = $null; $seen = @{}
    foreach ($line in (($latin1.GetString($Bytes) -split "`r?`n") + '[end]')) {
        if ($line -match '^\s*\[(.+)\]') {
            $section = $Matches[1]
            if ($null -ne $id) {
                if (-not $name) { throw "GameMap.ini: map $id has no name" }
                if ($seen[$id]) { throw "GameMap.ini: map $id twice" }
                $seen[$id] = $true

                if ($name.Length -gt 15) { Write-Warning "GameMap.ini: map $id's name '$name' cut to 15 bytes"; $name = $name.Substring(0, 15) }
                $table.Rows.Add("$id,$(Format-Text $name),$id")
            }
            $id = $null; $name = $null
            if ($section -match '^Map(\d+)$') { $id = [int]$Matches[1] } elseif ($section -ne 'end') { throw "GameMap.ini: section [$section] is no map" }
        } elseif ($line -match '^\s*Name\s*=\s*(.*?)\s*$') { $name = $Matches[1] }
    }
    return $table
}

function Read-Shop([byte[]]$Bytes) {
    $table = New-Table 'cq_goods' @('id', 'ownerid', 'itemtype')
    $p = 4
    for ($s = 0; $s -lt [BitConverter]::ToInt32($Bytes, 0); $s++) {
        $shop = [BitConverter]::ToUInt32($Bytes, $p); $items = [BitConverter]::ToInt32($Bytes, $p + 24); $p += 28
        for ($i = 0; $i -lt $items; $i++) { $table.Rows.Add("$($table.Rows.Count + 1),$shop,$([BitConverter]::ToUInt32($Bytes, $p))"); $p += 4 }
    }
    if ($p -ne $Bytes.Length) { throw "Shop.dat: read $p of $($Bytes.Length) bytes" }
    return $table
}

function Read-Region([byte[]]$Bytes) {
    $table = New-Table 'cq_region' ('id mapid type bound_x bound_y bound_cx bound_cy datastr data0 data1 data2 data3'.Split(' '))
    $lineNumber = 0
    foreach ($line in ($latin1.GetString($Bytes) -split "`r?`n")) {
        $lineNumber++
        $f = @($line -split '\s+' | Where-Object { $_ -ne '' })
        if (-not $f.Count) { continue }
        if ($f.Count -ne 12) { throw "region.ini line ${lineNumber}: $($f.Count) fields, 12 expected" }
        foreach ($c in 0, 1, 2, 3, 4, 5, 8, 9, 10, 11) { if ($f[$c] -notmatch '^\d+$') { throw "region.ini line ${lineNumber}: field $c is '$($f[$c])', not a number" } }
        if ($f[7] -ne 'NULL') { throw "region.ini line ${lineNumber}: a second text '$($f[7])', for which cq_region has no column" }
        $text = $(if ($f[6] -eq 'NULL') { '' } else { $f[6] })
        $table.Rows.Add((@($table.Rows.Count + 1) + $f[0..5] + @(Format-Text $text) + $f[8..11]) -join ',')
    }
    return $table
}

function Get-Sql($Table, [string]$Source) {
    if (-not $Table.Rows.Count) { throw "$($Table.Name): no rows from $Source" }
    $sql = New-Object Text.StringBuilder
    [void]$sql.Append("-- $($Table.Name): $($Table.Rows.Count) rows from the client's $Source`n")
    [void]$sql.Append("DELETE FROM ``$($Table.Name)``;`n")
    $columns = ($Table.Columns | ForEach-Object { "``$_``" }) -join ','
    for ($i = 0; $i -lt $Table.Rows.Count; $i += 200) {
        $batch = $Table.Rows.GetRange($i, [Math]::Min(200, $Table.Rows.Count - $i))
        [void]$sql.Append("INSERT INTO ``$($Table.Name)`` ($columns) VALUES`n(").Append(($batch -join "),`n(")).Append(");`n")
    }
    return $sql.ToString()
}

[void][IO.Directory]::CreateDirectory($Out)
$jobs = @(
    @{ File = 'ini\itemtype.dat'; Read = 'Read-ItemType' }
    @{ File = 'ini\MagicType.ini'; Read = 'Read-MagicType' }
    @{ File = 'ini\LevelExp.dat'; Read = 'Read-LevelExp' }
    @{ File = 'ini\GameMap.ini'; Read = 'Read-GameMap' }
    @{ File = 'ini\Shop.dat'; Read = 'Read-Shop' }
    @{ File = 'ini\region.ini'; Read = 'Read-Region' }
)
foreach ($job in $jobs) {
    $table = & $job.Read ([IO.File]::ReadAllBytes((Join-Path $Client $job.File)))
    [IO.File]::WriteAllBytes((Join-Path $Out "$($table.Name).sql"), $latin1.GetBytes((Get-Sql $table $job.File)))
    Write-Output ('{0}: {1} rows from {2}' -f $table.Name, $table.Rows.Count, $job.File)
}
exit 0
