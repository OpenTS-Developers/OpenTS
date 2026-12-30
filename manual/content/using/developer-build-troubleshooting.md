---
title: Developer-build troubleshooting
summary: Error messages when you build OpenTS or start your own build, and what to do about them.
category: troubleshooting
source_files:
  - docs/BUILDING.md
  - CMakeLists.txt
  - code/CMakeLists.txt
related:
  - type: using
    id: build-and-run
  - type: using
    id: game-data
---

These are the most common problems when you [build OpenTS yourself](/using/build-and-run/). For the version from the releases page, see [Startup errors](/using/game-data/#startup-errors).

## Preparing the build

These errors appear after `cmake -S . -B build ...`:

| Message | What to do |
| --- | --- |
| `cmake` or `git` isn't recognized | Install the program, and open a new PowerShell window |
| `thirdparty/... is empty. Fetch the submodules with:` | Enter `git submodule update --init --recursive`, and then repeat the CMake command |
| `could not find any instance of Visual Studio` | Install Visual Studio 2022 with **Desktop development with C++**. If you have it, but the Visual Studio Installer doesn't list it, set [`CMAKE_GENERATOR_INSTANCE`](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/BUILDING.md#configure-and-build) |
| `OpenTS requires MSVC 19.30 or newer.` or `OpenTS requires the Visual Studio 2022 MSVC toolchain.` | Use Visual Studio 2022, with `-G "Visual Studio 17 2022"` in a new build folder |
| `OpenTS targets Win32 and x64.` | Use `-A Win32` or `-A x64`, in a new build folder |
| `Does not match the platform used previously` | The folder already has a build for the other platform. Use another one, such as `-B build/x64` |
| `Does not match the generator used previously` | The folder was prepared for another version of Visual Studio or another program. Use a new one, such as `-B build/vs2022` |
| An error while downloading `bgfx`, `bx` or `bimg` | Check the connection to the internet, and repeat the command. For a computer without one, see [`docs/BUILDING.md`](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/BUILDING.md#building-without-internet) |

Before you delete a build folder, copy the [saved games and other files](/using/build-and-run/#files-of-a-build) that you need from it.

## Starting the game

| Problem | What to do |
| --- | --- |
| There is no new program in `Run` | It is in [`build/bin/Release` or `build/bin/Debug`](/using/build-and-run/#files-of-a-build) |
| `Failed to initialize. Please reinstall.` | Usually the game doesn't find its files. Start it with [`-DATADIR`](/using/build-and-run/#game-files) and the folder that has `TIBSUN.MIX`. If you did, look into the [debug log](/using/game-data/#missing-files) |
| `The data directory cannot be used:` | The game can't find the folder. If the message shows a path without a drive, such as `Run\`, the game looks for it next to the program. Enter the whole path, or `"$PWD\Run"` in PowerShell |
| `Cannot open ...` and `Restore the ui folder supplied with this build beside the executable.` | Build again to copy the folder `ui`. If the message comes back, look for old copies of its files in the folders of the game, because they are used first |
| A window about a failed assertion | A check in the debug build has found an error. See [Assertions](/systems/developer-mode/#assertions) for the buttons |
| A crash report has no names of functions | Put the [`.pdb` file](/using/crash-reports/#function-names) of the same build next to the program |
