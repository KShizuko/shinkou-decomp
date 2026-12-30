# Shinkou Client

Targeting Era of Faith patch 2107.

## Layout

- `src\3DBaseCode` - the exe's base code: textures, animations, 3D parts and roles, the input, the string packer
- `src\3dgamemap` - the map: terrain, layers, map objects, effects, weather, path finding
- `src\3drole` - the roles, the hero, items, magic, teams and trade; `Network`: the messages
- `src\MyShell` - the application, its dialogs and controls, the resources; `client.vcxproj` (`belief.exe`)
- `src\clientlib.vcxproj` - the four folders above as a library, for the exe and its tests
- `src\C3_CORE_DLL` - `C3_CORE_DLL.dll`: the 3D engine on Direct3D 9
- `src\NDSound` - `NDSound.dll`: sound
- `src\DataModule` - `DataModule.dll`: the animation packages
- `tests\<module>` - a CppUnitTest project per module
- `props\shinkou.props` - the settings every project shares
- `shinkou.sln` - the solution

## Third-party code

`src\NDSound`'s `dmutil` and `dsutil` files and `3DSound.cpp` start from Microsoft's DirectX SDK samples and keep their notices.

## Requirements

- Visual Studio 2026 (Community or above) with the **Desktop development with C++** workload, the **v145** toolset (MSVC 14.50)
  and **C++ MFC for v145 build tools (x86 & x64)**.
- Windows SDK 10.0.26100.0 (no DirectX SDK is needed).

## Build

From a Developer Command Prompt:

    msbuild shinkou.sln /m /p:Configuration=Release /p:Platform=Win32

`Debug` builds the same way. Everything lands in `bin\<Configuration>\`: `belief.exe`, `C3_CORE_DLL.dll`, `NDSound.dll`, `DataModule.dll`
and the test DLLs (`*_tests.dll`). Opening `shinkou.sln` in Visual Studio works as well; pick `Win32`.

## Tests

From `bin\Release` (or `bin\Debug`), in PowerShell:

    vstest.console.exe (Get-ChildItem *_tests.dll) /Platform:x86

Some tests write fixture files next to their sources, under `tests\<module>\fixtures`. The records of the messages and of
the game's files are checked while the tests compile (`static_assert`).

## Run

The client needs the game's data files of patch 2107 (`ani`, `data`, `ini`, `map`, `music`, `sound`, `C3.Dnp`, `data.Dnp`, `Server.dat` and
the rest of the original folder, without its executables). Put the built exe and its three DLLs into that folder and start it as the launcher did:

    belief.exe blacknull

Any other command line shows a message and quits. The client asks the address `Server.dat` names, on port 9958.
`distributable\Server.dat` is a sample list for a server of one's own: one server, `Shinkou`, at `127.0.0.1`. It goes over the original's.