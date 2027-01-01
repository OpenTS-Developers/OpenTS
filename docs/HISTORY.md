# History

OpenTS comes from a reconstruction of the original game, made with the help of the source code that Electronic Arts released for other Command & Conquer games. [ACKNOWLEDGEMENTS.md](../ACKNOWLEDGEMENTS.md) lists the people and projects behind this work.

## The original game

Westwood Studios released *Command & Conquer: Tiberian Sun* in 1999 and the expansion *Firestorm* in 2000. Their source code hasn't been released. Compiling a program removes the comments and most of the names and file structure of its source code. So for decades, changing the engine meant reading machine code, working out what it does, and patching the finished program. The community did a lot this way, but each change took a lot of work and broke easily.

The reconstruction is based on the last English (US) version of the game:

```text
GAME.EXE; v2.03[EN]; Monday 5th June, 2000 (21:26:42)
MD5: C2C58CBBF83AF0458DC44EF64A3C011F
```

## Released source code

Westwood used the same code in many of its games, and Electronic Arts has released the source code of some of them under the GPL. These releases contain much of the code that Tiberian Sun is built on, but not its finished engine.

The reconstruction started with the code of Red Alert from the [Remastered Collection](https://github.com/electronicarts/CnC_Remastered_Collection), released in 2020. Later it moved to the more complete [Red Alert source code](https://github.com/electronicarts/CnC_Red_Alert) from 2025. Shared code also comes from [Tiberian Dawn](https://github.com/electronicarts/CnC_Tiberian_Dawn), [Renegade](https://github.com/electronicarts/CnC_Renegade), and [Generals and Zero Hour](https://github.com/electronicarts/CnC_Generals_Zero_Hour).

Everything else was reverse engineered from the finished game with the help of these releases. No other source material from Westwood was used. Files derived from the code of Electronic Arts keep its copyright notices, and the additional terms under section 7 of the GPL, at the end of [LICENSE.md](../LICENSE.md), apply to this material.

## Matching the original

The current reconstruction began in 2024. Each function was reconstructed in C++, compiled with a compiler from the time of the original game, and compared with the original program, instruction by instruction. For a single function, identical instructions are better evidence than playing the game. The game was also tested, to check that everything works together.

These tools were used:

- The original compiler, or the closest version that could be found. Programs made with MSVC 6 or later contain a "Rich header", which shows the versions of the compiler and linker.
- A disassembler and decompiler with a database for the names and types that were found.
- A tool that makes object files from the original program.
- [objdiff](https://github.com/encounter/objdiff), which compares these with the object files of the reconstructed code.

In the last part of this work, AI tools (Codex, Claude and DeepSeek) suggested code for functions that didn't match yet. Developers checked and compiled each suggestion and compared it with the original program.

When OpenTS was first released, some functions didn't match yet. Since then, the whole program file has been matched, and the fixes from this work are being ported to OpenTS. No difference in how the game behaves is known.

### What makes it hard

Small things change what the old compiler makes of a function:

- The compiler isn't consistent. Other code nearby can change the result.
- One inlined function too many or too few can keep a function from matching.
- `static` matters even for a `static const` value that the compiler optimizes away. In `Dropship_Screen`, adding the right constants raised the match from 65% to 98%. They can often be found in the program as data that nothing uses.
- In each object file, global variables without an initial value (the BSS section) are sorted by a hash of their names. To get the same order, you usually need the original names. If the hash is known, another name that gives the same order can be guessed or found by brute force.
- The compiler sometimes swaps vtables or changes RTTI flags for no visible reason.
- The order of the includes changes the order of code and data, mostly for inline functions, vtables and other things that the compiler generates.

## Names and files

### File names

Most file names are in the source code of Red Alert and Renegade. Tiberian Sun, Red Alert 2 and Yuri's Revenge also print many of them in debug and error messages.

The other names are guesses, but good ones. Visual Studio sorted the files of a project by name, and the linker kept this order. So the neighbors of a file in the program show which names are possible, and what the code does narrows them down further. Adding a file with a possible name to the project then quickly shows whether it ends up in the right place.

Some of the original headers contained static initializations, so each file that included them has its own copy in the program. Each new set of copies shows where the functions and data of the next file begin.

### Files that start with an underscore

Files such as `_map.cpp`, `_rules.cpp` and `_mixfile.cpp` contain global variables and their initialization. In Red Alert, most of these are in `globals.cpp`. Tiberian Sun has them in more files.

Many of these variables are at the start of the program, so the names of their files probably came before all others in the alphabet. An underscore is the most likely first character, because Westwood used it in other games: Red Alert has `_WSPROTO.CPP` next to `WSPROTO.CPP`, and the folder `wwlib` of Renegade has many such files.

### Files with the extension `.hh`

Red Alert has nearly all of its definitions in one file, `defines.h`. In the reconstruction, each group of definitions has its own file. The extension is `.hh` instead of `.hpp` because comments in the original `rules.ini` mention files with this extension.

### Dialogs, controls and texts

The names of dialogs and controls come from Red Alert 2, whose different dialog system shows what many of them were probably called. Some versions of Tiberian Sun and Red Alert 2 also print them in debug messages.

Red Alert 2 stores its texts together with their names. Comparing these texts with those of Tiberian Sun gave the original names, except for texts that were new in Firestorm and aren't in Red Alert 2.

## From TibSun to OpenTS

The [TibSun archive](https://github.com/OpenTS-Developers/TibSun) keeps the reconstructed code as it was before OpenTS, without any files of the game. It is there for reference and for comparing with the original game.

OpenTS started from this code, but its Git history doesn't include that of the archive. OpenTS now uses C++20, CMake and Visual Studio 2022, and gets fixes and new features. Its code doesn't have to match the original program anymore. Comparing with the original is still the best way to find out how something used to work, but the goals of the project and [compatibility](../CONTRIBUTING.md#compatibility-boundaries) decide what a change should do.

The first release, 0.1.0, came out on August 27, 2026.
