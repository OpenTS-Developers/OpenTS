# Building OpenTS

OpenTS is built with Visual Studio 2022 on Windows, as a 32-bit program (`Win32`) or a 64-bit program (`x64`).

If you only want to build the game and start it, follow the [short instructions](https://opents-developers.github.io/OpenTS/using/build-and-run/) in the manual. It also has a list of [common errors](https://opents-developers.github.io/OpenTS/using/developer-build-troubleshooting/).

## Supported target

To build OpenTS, you need:

- Windows
- Visual Studio 2022 with the workload **Desktop development with C++** and a Windows SDK. The compiler has to be MSVC 19.30 or newer
- CMake 3.23 or newer
- Git

Other compilers and systems aren't supported.

The finished program needs a processor with SSE4.1, because the graphics library bgfx uses it without checking. The compiler option `/arch:SSE2` doesn't change this. AMD's desktop processors have had SSE4.1 since the FX series, and Intel's since the later models of the Core 2. Some low-power processors of that time don't have it.

GitHub builds and tests Debug and Release for both platforms after every change to the engine. They were last checked by hand on September 11, 2026, with CMake 4.3.3, Visual Studio 17.14, MSVC 19.44 and Windows SDK 10.0.26100. The Win32 version has been played much more than the x64 version.

## Configure and build

Get the source code together with its submodules:

```powershell
git clone --recurse-submodules https://github.com/OpenTS-Developers/OpenTS.git
```

If you already have it without them, enter `git submodule update --init --recursive`.

Then run these commands in the folder of the source code:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
cmake --build build --config Debug
cmake --build build --config Release
```

A build folder can only have one platform, so use another one for x64:

```powershell
cmake -S . -B build/x64 -G "Visual Studio 17 2022" -A x64
cmake --build build/x64 --config Debug
cmake --build build/x64 --config Release
```

If you have a copy of Visual Studio that the Visual Studio Installer doesn't list, tell CMake its folder and full version number, for example with `-DCMAKE_GENERATOR_INSTANCE="C:/VS2022,version=17.14.37614.0"`.

### Output

The finished files are in `bin/<configuration>/` in the build folder:

| Configuration | Files |
| --- | --- |
| Debug | `GameD.exe`, `GameD.pdb`, `GameD.map`, `Language.dll`, `ui/` |
| Release | `Game.exe`, `Game.pdb`, `Game.map`, `Language.dll`, `ui/` |

`ui/` is a copy of the folder in the source code. Each build updates it, even if only a file in `ui/` has changed. Files that you delete or rename in the source code stay in the copy.

### Starting the game

Start the program with the folder of your game, for example:

```powershell
.\build\bin\Debug\GameD.exe -DATADIR="C:\Games\Tiberian Sun"
```

The game doesn't write anything to this folder. Settings, saves and logs go into the folder of the program, or into the one that you choose with `-USERDIR`.

Visual Studio and VS Code start the game with the files in `Run/`. For Visual Studio, you can choose another folder with `-DOPENTS_GAME_DIR=<folder>` when you configure. This only works if the path has no spaces.

### Visual Studio Code

The repository has settings, tasks and launch configurations for VS Code. Install the recommended extensions, then build with Ctrl+Shift+B or start the game with F5. All of this uses the Win32 build in `build/`.

## Tests

The tests don't need the files of the game:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

The test programs are in `test-bin/<configuration>/` in the build folder. Most of them use [doctest](https://github.com/doctest/doctest), and CTest shows each of their test cases separately, such as `audiohandle.the index is masked`. To run a single case, start the program with `-tc="the index is masked"`. `*` stands for any text.

The test `sdlwindow` only exists if you configure with `-DOPENTS_DESKTOP_TESTS=ON`. It opens a window and moves the mouse, so don't use the computer while it runs. It fails if another window has the keyboard focus.

## Dependencies

| Library | Used for | Where it comes from |
| --- | --- | --- |
| [bgfx](https://github.com/bkaradzic/bgfx) with bx and bimg | Graphics | Downloaded when you configure a build folder for the first time. The submodule `thirdparty/bgfx.cmake` determines the versions |
| [miniz](https://github.com/richgel999/miniz) | Compression in PNG files and replays | Included in bimg |
| [SDL 3](https://github.com/libsdl-org/SDL) | Window, keyboard and mouse | Submodule |
| [miniaudio](https://github.com/mackron/miniaudio) | Sound | Submodule |
| [RmlUi](https://github.com/mikke89/RmlUi) and [FreeType](https://freetype.org) | User interface and its fonts | Submodules |
| [Dear ImGui](https://github.com/ocornut/imgui) | Developer overlays | Submodule |
| [doctest](https://github.com/doctest/doctest) | Tests | Submodule |
| [LZO](https://www.oberhumer.com/opensource/lzo/) 2.10 | Compression in saves, maps and network packets | Copy in `thirdparty/lzo` |
| [musl](https://musl.libc.org) 1.2.5 | Sine, power and other math functions | Copy in `thirdparty/musl` |

`thirdparty/CMakeLists.txt` turns off the parts of these libraries that OpenTS doesn't use.

If you update a library, do only that in the pull request.

### Building without internet

Download bgfx, bx and bimg yourself, in the versions that `thirdparty/bgfx.cmake/CMakeLists.txt` names. Then set `-DBGFX_DIR=`, `-DBX_DIR=` and `-DBIMG_DIR=` to their folders when you configure. The build doesn't patch these folders, so apply the [patches](#patches) yourself.

### Patches

The build applies the patches in `thirdparty/patches` to the downloaded libraries:

- `bx-no-popcnt.patch` removes the processor instruction POPCNT, which some processors with SSE4.1 don't have.
- `bgfx-warp-adapter.patch` lets the game use WARP, the software renderer of Windows, if the graphics card doesn't support Direct3D 11.

### LZO and musl

LZO is only released as an archive, and OpenTS needs only a few files of musl. This is why the repository has copies of the needed files instead of submodules. To update LZO or musl, replace the files here with the same files from the new release. If the copyright notices in the musl files have changed, update `thirdparty/licenses/musl-fdlibm.txt` too.

Outside of `code/audio` and `code/ui`, use `sin`, `cos`, `pow`, `log` and the other functions in `code/detmath.h` instead of those from `<cmath>`. In `<cmath>`, some of their results are different in Win32 and x64 builds, so a match between the two would go out of sync. The files in `thirdparty/musl/src/math` are unchanged. `thirdparty/musl/shim` has the headers that they need to compile with MSVC.

## Build identity

The version number is in `project(OpenTS VERSION ...)` in `CMakeLists.txt`. A label such as `beta1` goes into `OPENTS_VERSION_PRERELEASE` below it. Both have to match the development version in `manual/data/releases.yaml`, and `python manual/tools/manage.py check` tests this.

The game shows the version with the commit and the platform, such as `0.3.0 (ab12cd3, x64)`, or `0.3.0 (ab12cd3, modified, x64)` if you have changed files that are in Git. With `-DOPENTS_OFFICIAL_BUILD=ON`, it leaves out the commit. The title screen and crash reports have this text. The debug log always has the commit, on a separate line.

Release candidates get their label from the Git tag. If `OPENTS_VERSION_PRERELEASE` is empty, a build of a commit with the tag `v0.3.0-rc1` is called `0.3.0-rc1`, unless the commit also has the tag `v0.3.0`. If it is empty, you can also set a label yourself with `-DOPENTS_VERSION_LABEL=rc1`. CMake remembers it for this build folder until you configure with `-DOPENTS_VERSION_LABEL=`.

Saves and the LAN lobby compare the three numbers, not the label, the commit or the platform. Saves also have a [serial number](SAVE-FORMAT.md#versions), and network packets have a product ID, `OPENTS` in `code/ipxgconn.h`. The game doesn't notice when a Win32 and an x64 build are mixed. Don't do this, because [it hasn't been tested](https://opents-developers.github.io/OpenTS/using/compatibility-and-saves/#win32-and-x64).

In the code, the version is in the generated headers `opents_version.h` and `opents_build.h`. Only include `opents_build.h` if you need the commit, because every file that includes it is compiled again after each commit.

## Continuous integration

These workflows on GitHub build OpenTS. All of them build Win32 and x64 and run the tests.

| Workflow | Runs | Result |
| --- | --- | --- |
| `Engine` | For pull requests that aren't drafts, and for pushes to `main` and `release/*`, if they change the engine or its build. Also when started by hand | Debug and Release builds to download. For a pull request, a comment with the links |
| `Engine nightly` | Once a day, if there was a new commit in the last 25 hours, or when started by hand | Debug and Release builds to download |
| `Engine release` | When a release is published on GitHub | Release builds, attached to the release as `OpenTS-v0.3.0-Win32.zip` and `OpenTS-v0.3.0-x64.zip`, and the generated release notes |

The downloads include the program, `Language.dll`, the `.pdb` file, `ui/` and the licenses. [Releasing OpenTS](RELEASING.md) explains how to make a release.

## Experimental build with clang-cl on Linux

You can also build OpenTS on Linux with clang-cl, to find code that only compiles with MSVC. This isn't supported. The program may crash or work incorrectly, even if it compiles without errors.

You need Ninja, `clang-cl`, `lld-link`, `llvm-lib`, `llvm-mt` and `llvm-rc`, and a folder with the files of Visual Studio and the Windows SDK:

```bash
cmake -S . -B build/clang-cl -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/clang-cl-msvc.cmake \
  -DOPENTS_MSVC_ROOT=/path/to/msvc
cmake --build build/clang-cl
```

This makes a 32-bit program. For x64, add `-DOPENTS_TARGET_ARCH=x64` and use another build folder.

The build also writes `compile_commands.json`. `.vscode/c_cpp_properties.clang.example.json` shows how to use it in VS Code.
