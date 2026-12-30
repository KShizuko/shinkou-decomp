# Shinkou Server

A game server for the Era of Faith client, build 2107: MsgServer, NpcServer and AccountServer, with a world to play in.

It is not the publisher's server, and not new code either. The servers are built on older server source of the studio that made the game, written for a sister
game and changed to speak with this client. The client's messages and data files decide what the server says and which items,
skills and maps there are. The people, monsters, drops and quests, and every rule the client does not show, are that source's or were written for this server: they
are not known to be the original game's.

## What you need

- Windows, and Visual Studio 2026 (version 18), Community or above, with "Desktop development with C++": MSVC v145, Windows SDK 10.0.26100, C++ MFC for v145
  (x86), C++ CMake tools for Windows.
- MariaDB 10.11 on 127.0.0.1, port 3306 (tested with 10.11.16, through the bundled MariaDB Connector/C 3.3.19). The port is compiled in: `DBCOMPAT_PORT` in
  the two files `DbCompat.h` under `src`.
- A 2107 client. The servers need its maps and some of its data files, and they must be the client's own: with others the client and the server disagree.

## Build

In a "Developer PowerShell for VS 2026", in this folder. First the bundled MariaDB connector, once:

```powershell
cmake -S vendor\mariadb-connector-c-3.3.19-src -B vendor\build -G "Visual Studio 18 2026" -A Win32 -DWITH_UNIT_TESTS=OFF -DWITH_CURL=OFF -DWITH_SSL=SCHANNEL -DCLIENT_PLUGIN_REMOTE_IO=OFF
cmake --build vendor\build --config Release --target mariadbclient libmariadb
```

then the servers and their tests:

```powershell
msbuild shinkou.sln /m /p:Configuration=Release /p:Platform=Win32
vstest.console (Get-ChildItem bin\Release\*_tests.dll).FullName /Platform:x86
```

The programs go to `bin\Release`. Only Win32 (x86) can be built.

## The databases

With `$maria` MariaDB's `bin` folder and `$c` the client's folder. If there is no MariaDB yet, one for these servers, once, and its start:

```powershell
& "$maria\mariadb-install-db.exe" "--datadir=$PWD\bin\data" --port=3306
Start-Process "$maria\mariadbd.exe" "--datadir=`"$PWD\bin\data`"", '--port=3306', '--bind-address=127.0.0.1'
```

The tables, the client's rows, this server's rows, the accounts, and the servers' logins, in this order:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\client-data.ps1 -Client $c
$m = "$maria\mariadb.exe"; $to = '-uroot', '-h127.0.0.1', '-P3306'
& $m $to -e "CREATE DATABASE xy CHARACTER SET latin1; CREATE DATABASE account CHARACTER SET latin1"
$game = @('database\xy_tables.sql') + (Get-ChildItem database\client\*.sql).FullName + 'database\xy_content.sql'
foreach ($f in $game) { cmd /c "`"$m`" $to --default-character-set=latin1 --binary-mode xy < `"$f`"" }
cmd /c "`"$m`" $to --default-character-set=latin1 --binary-mode account < database\account.sql"
& $m $to -e "CREATE USER 'shinkou_ms'@'127.0.0.1' IDENTIFIED BY 'change_me'; GRANT ALL ON xy.* TO 'shinkou_ms'@'127.0.0.1'; CREATE USER 'shinkou_acc'@'127.0.0.1' IDENTIFIED BY 'change_me'; GRANT ALL ON account.* TO 'shinkou_acc'@'127.0.0.1'"
```

`shinkou_ms` is MsgServer's and NpcServer's login, set in their files; the AccountServer's is in
`distributable\AccountServer\gameserver.cfg`: the player limit, the server's number, then host, user, password and database. For passwords of your own change both sides. Loading `xy_tables.sql` again erases every
character, `account.sql` every account.

| account / password | character | |
|---|---|---|
| izanami / izanami | Izanami[PM] | Warrior, female |
| izanagi / izanagi | Izanagi[GM] | Mage, male |

Both are level 120, the highest, and stand in Aldica with the best equipment of their class (+8, luck 5 and a bonus of 60 on every piece), every skill of their class at its
last level, weapon skill 20, a horse in the bag and 100,000,000 gold, with ten times that in the storage. Izanami fights with sword and shield, Izanagi with a two-handed staff.

`[PM]` or `[GM]` in a name gives the game masters' commands of `docs\USAGE.md`; `[PM]` is the higher rank, and `/uplev`, `/awarditem` and `/awardmagic` make of a character what
you like. More accounts: the same guide, section 7.
**Change these passwords, or delete the accounts, before anyone else can reach the server.**

## Run

`distributable\` holds the two server folders with their settings. Add the programs and the client's files:

```powershell
Copy-Item bin\Release\MsgServer.exe, bin\Release\NpcServer.exe distributable\GameServer
Copy-Item bin\Release\AccountServer.exe distributable\AccountServer
New-Item -ItemType Directory -Force distributable\GameServer\ini, distributable\GameServer\map, distributable\GameServer\gmlog | Out-Null
Copy-Item "$c\ini\GameMap.ini", "$c\ini\AdditiveSize.ini" distributable\GameServer\ini
Copy-Item "$c\map\map", "$c\map\puzzle" distributable\GameServer\map -Recurse
```

Start MariaDB, `AccountServer.exe`, `MsgServer.exe`, `NpcServer.exe`, each from its own folder. Close them in the reverse order. Restart them at least every three
weeks: their timers stop after about 24 days.

### The client

In a copy of the client, set `Server1=Shinkou` and `Ip1=127.0.0.1` in `Server.dat`, and start it in its folder with `.\belief.exe blacknull`; without the word it asks for its launcher.

### Settings

- For players on other machines: `LISTENADDRESS` in `AccountServer\config.ini` and `GameServer\shell.ini`, `ACCOUNT_IP` in `shell.ini` and `GAMESERVER_IP` in
  `GameServer\config.ini` are this machine's own address, and so is `Ip1` in their clients. The login port is 9958, the game port 5816. Port 9865 is between the
  servers: keep it closed to the outside.
- The server name `Shinkou` is the same in `account.ini`, `shell.ini`, `GameServer\config.ini` and the client's `Server.dat`.
- `LOGINNAME` and `PASSWORD` are the same in `GameServer\shell.ini` and `AccountServer\account.ini`.

The windows, the console and the game masters' commands are in `docs\USAGE.md`.

## Third-party code

The servers' own source carries the studio's copyright (tqdigital, 2001 to 2003, in the About windows) and came without a licence: nothing here grants one.

`vendor/mariadb-connector-c-3.3.19-src` is MariaDB Connector/C 3.3.19, unmodified, under the GNU Lesser General Public License 2.1 (its `COPYING.LIB`; the zlib it
bundles under its own licence, `external/zlib/LICENSE`). The servers link it statically; its full source is here, so they can be rebuilt against a changed copy.