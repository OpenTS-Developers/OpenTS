---
title: Build and run
summary: How to build OpenTS from its source code and start it with the files of the original game.
category: getting-started
source_files:
  - docs/BUILDING.md
  - CMakeLists.txt
  - code/CMakeLists.txt
  - code/language/CMakeLists.txt
related:
  - type: using
    id: game-data
  - type: using
    id: developer-build-troubleshooting
---

You only need this if you want to change the program itself or try changes that aren't in a [download](/using/project-status/#downloads) yet.

## Requirements

Install these programs:

- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the workload **Desktop development with C++**, which includes a Windows SDK
- [CMake](https://cmake.org/download/) 3.23 or newer
- [Git for Windows](https://git-scm.com/)

You also need the files of [Tiberian Sun](/using/game-data/), because the source code doesn't include them.

## Building

Open PowerShell in the folder where you want to have the source code, and enter these commands. Change the path in the last one to the folder of your game:

```powershell title="PowerShell"
git clone --recurse-submodules https://github.com/OpenTS-Developers/OpenTS.git
cd OpenTS
cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
cmake --build build --config Release
.\build\bin\Release\Game.exe -DATADIR="C:\Games\Tiberian Sun"
```

They download the source code, prepare the folder `build`, build the program and start it. The third command also needs the internet the first time, because it downloads the library for the graphics.

After changing the source code, only repeat the last two commands. If one of them shows an error, see [Developer-build troubleshooting](/using/developer-build-troubleshooting/).

### Debug builds

Use `Debug` instead of `Release` to look for errors with a debugger, or to use the [developer mode](/systems/developer-mode/). The program is then called `GameD.exe`:

```powershell title="PowerShell"
cmake --build build --config Debug
.\build\bin\Debug\GameD.exe -DATADIR="C:\Games\Tiberian Sun"
```

### 64-bit builds

Use another folder for the 64-bit version, because each build folder can only have one platform. Don't use saved games of one version with the other, because this [hasn't been tested](/using/compatibility-and-saves/#win32-and-x64):

```powershell title="PowerShell"
cmake -S . -B build/x64 -G "Visual Studio 17 2022" -A x64
cmake --build build/x64 --config Release
.\build\x64\bin\Release\Game.exe -DATADIR="C:\Games\Tiberian Sun"
```

## Files of a build

| Build | Folder | Files |
| --- | --- | --- |
| Release | `build/bin/Release` | `Game.exe`, `Game.pdb`, `Game.map`, `Language.dll`, `ui` |
| Debug | `build/bin/Debug` | `GameD.exe`, `GameD.pdb`, `GameD.map`, `Language.dll`, `ui` |

The folder `ui` is a copy of the one in the source code. If you change something in the original, build again to copy it. Files that you have deleted or renamed there stay in the copy, so delete them yourself.

The game saves options, saved games, logs and crash reports next to the built program. **If you delete the folder `build`, they are deleted too.** To save the player's files somewhere else, use [`-USERDIR`](/using/command-line/#user-directory). Crash reports are always next to the program.

## Game files

With [`-DATADIR`](/using/command-line/#data-directory), a build can use the installed game directly, without changing anything in its folder.

You can also copy the files of the game into the folder `Run` of the source code. Git ignores everything that you put there, and Visual Studio and VS Code use this folder automatically. In PowerShell, start the game like this:

```powershell title="PowerShell"
.\build\bin\Release\Game.exe -DATADIR="$PWD\Run"
```

Don't shorten this to `-DATADIR=Run`. A path like this starts in the folder of the program, so the game would look in `build\bin\Release\Run`.

## Visual Studio

After the third command under [Building](#building), open `build/OpenTS.sln` and start the project `OpenTS`. It uses the files in `Run`. To use another folder, enter this command:

```powershell title="PowerShell"
cmake -S . -B build -DOPENTS_GAME_DIR="C:/Games/TiberianSun"
```

This only works if the path has no spaces, and the same applies to the path of the source code when you use `Run`. Otherwise, put quotes around the path in the project's properties, under **Debugging** and **Command Arguments**.

In VS Code, install the recommended extensions and press F5. Choose `Debug OpenTS: Debug build (GameD.exe)` or `Debug OpenTS: Release build (Game.exe)`. Both build the Win32 version first.

## Tests

The automatic tests don't need the files of the game:

```powershell title="PowerShell"
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## More information

The source code includes two guides:

- [`docs/BUILDING.md`](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/BUILDING.md) has all the details about the build, including how to build without an internet connection.
- [`CONTRIBUTING.md`](https://github.com/OpenTS-Developers/OpenTS/blob/main/CONTRIBUTING.md) has the rules for changes that you want to add to OpenTS. Talk to the developers before you start on a larger one.
