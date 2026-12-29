# Developer documentation

- [Building OpenTS](BUILDING.md): requirements, commands, tests, libraries, version numbers and automatic builds
- [Style](STYLE.md): formatting, names, files and C++
- [Releasing OpenTS](RELEASING.md): release branches, candidates, patches and which builds work together
- [Contributing](../CONTRIBUTING.md): how to propose and submit a change
- [History](HISTORY.md): where the code comes from, how it was reconstructed, and why some of it looks unusual

File formats:

- [Saved games](SAVE-FORMAT.md): the structure of a `.SAV` file
- [Replays](replay/REPLAY-FORMAT.md): the `.cncr` format, which several engines can share, with its schema in [replay.proto](replay/replay.proto)
- [Replay code](replay/FORMAT-LAYER.md): how `code/replay/` reads and writes this format
- [Launch requests](launch/launch.proto): the schema of the file that a launcher uses to start OpenTS. The manual has [a page about it](https://opents-developers.github.io/OpenTS/formats/launch-request/)

[ts-patches in OpenTS](TS-PATCHES.md) lists the patches of CnCNet for the original game, and what OpenTS does instead of each one.

The manual has [pages about the engine](https://opents-developers.github.io/OpenTS/internals/), such as its classes, movement and sound.

## Folders

| Folder | Contents |
| --- | --- |
| `code/` | The engine. Most of the original code is directly in this folder |
| `code/audio/` | Playing sounds and music |
| `code/sdl/` | The window, mouse and keyboard, with SDL |
| `code/ui/` | The screens that use RmlUi, and the developer overlays |
| `code/vqalib/` | Playing movies in the VQA format |
| `code/launch/`, `code/replay/`, `code/proto/` | Launch requests, replays, and the Protocol Buffers encoding that both use |
| `code/language/` | `Language.dll`, with the texts and dialogs of the game |
| `ui/` | Layouts, styles and fonts of the RmlUi screens |
| `manual/` | The [manual](../manual/README.md) for players and modders, and the change notes |
| `tests/` | Automatic tests. They don't need the files of the game |
| `tools/` | Python tools for replays |
| `thirdparty/` | Libraries. Most are Git submodules |
| `cmake/` | Parts of the build |
| `Run/` | Folder for the files of the game, so that you can [start your build](BUILDING.md#starting-the-game) |
