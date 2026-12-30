# Layer references

`check_layers.py` shows where the source code doesn't follow a planned order of layers. The layers are only a proposal so far: the files haven't been moved, CTest doesn't run the script, and nothing fails if somebody adds a reference.

[`layers.toml`](layers.toml) says which layer each source file belongs to. It lists some folders, such as `code/audio/` and `code/ui/`, and all other files by name. A name in a `files` list wins over the folder. `code/language/` and `code/vqalib/` aren't checked. The file also says which layers each one may use:

| Layer | Contents | May use |
| --- | --- | --- |
| `core` | Files, streams, compression, INI, timers, math, reading and writing saves | nothing |
| `platform` | Window, input, sockets, the crash handler | `core` |
| `gfx` | Surfaces, blitters, palettes, shapes, fonts, voxels, decoding of movies | `core`, `platform` |
| `audio` | The mixer, decoders, streams, and output device | `core`, `platform` |
| `net` | Transport, packets, timing | `core`, `platform` |
| `sim` | Everything that has to be the same for all players: objects, types, houses, rules, map cells, logic, triggers | `core` |
| `ui` | The RmlUi screens and the original gadgets, dialogs and menus | `core`, `platform`, `gfx`, `audio`, `sim` |
| `view` | The screen during a match: tactical view, display classes, sidebar, radar, sound cues, movies | all layers above except `net` |
| `app` | Startup, the main loop, setting up a match, the save manager, tasks without a window | all layers |

## Running it

Build the engine in Debug. Then start the script with the folder of the object files:

```powershell
python tests/layers/check_layers.py --objects build/code/OpenTS.dir/Debug
```

You need Python 3.11 or newer. For each pair of layers, the script shows how many pairs of files have a reference that isn't allowed. `--list` also shows the files:

```text
sim/techno -> view/tactical
```

The script stops with an error if a source file has no layer or no object file, or if `layers.toml` has a file that doesn't exist. Add new source files to one of the `files` lists, without their extension.

Always compare results from the same configuration, because Release builds have slightly fewer references than Debug.

## What it finds

The script reads the symbols from the object files. A reference is counted if a source file uses a function or variable that is defined in exactly one other source file.

It doesn't find includes, virtual calls, inheritance, or code in headers, such as inline functions and templates. So even if nothing is shown for a layer, it may still not link without the layers above it.

## Comparing with an earlier result

`--baseline <file> --update` saves the current pairs of files. After that, `--baseline <file>` fails if there is a new pair, or if a saved one doesn't exist anymore. With `--stale allow`, only new pairs are an error. More references between two files that are already in the list don't matter.

`python tests/layers/test_check_layers.py` tests the script itself.
