---
name: save-serial-lockfile
description: Use when an OpenTS change touches a save or checksum function (a Serialize function, a function taking SaveStreamClass, Compute_CRC, Compute_Game_CRC, Object_CRCs, Add_CRC, Put_All, Get_All, or the SERIALIZE_BIT macro), when a change alters the save layout or what the simulation computes, when tests/saveserial/functions.txt may be stale, or when the saveserial test fails. Classifies the change, sets GameVersionSerial, runs the harness, verifies that only intended hashes changed, and replaces functions.txt.
---

# Test and update the save-serial lockfile

`tests/saveserial/functions.txt` is a tracked table of hashes of the normalized text of selected functions in `code/`. The `saveserial` harness reads the source tree when it runs, compares the current hashes with the table, and fails when they differ. Comments, whitespace, and line endings do not change a hash.

The table is a text tripwire for `GameVersionSerial`, not a proof of compatibility. The serial rule covers more than the harness sees: a change to what the simulation computes needs a raise even when no tracked function changed, and a hash change needs no raise when the saved bytes and computed values stay the same.

## Read first

- `docs/SAVE-FORMAT.md#versions` owns the serial rule and what the harness tracks.
- `docs/BUILDING.md#configure-and-build` gives the generator, platform, and build directory.
- The comment above `OPENTS` in `code/ipxgconn.h` owns the network product ID rule: the first change in a release cycle to a global channel packet, the event table, or what a network game computes raises that ID; later changes in the same cycle raise `GameVersionSerial` instead.

## 1. Classify the change

The harness scans every `.cpp`, `.h`, `.hh`, and `.hpp` file under `code/`, tracked or not, and hashes:

- every function definition whose parameter list uses `SaveStreamClass`;
- every function definition whose name contains `Serialize`, except functions named `Serialize_Fields`, which the save format version covers;
- every function definition named exactly `Compute_CRC`, `Compute_Game_CRC`, `Object_CRCs`, `Add_CRC`, `Put_All`, or `Get_All`;
- the `SERIALIZE_BIT` macro.

A table line is `<hash> <file> <signature>`. A definition inside a class body has no class qualifier, so several classes in one header can share a signature; the harness numbers the repeats ` #2`, ` #3` in file order. Consequences:

- A function that moves to another file or changes its signature, including a renamed parameter, shows as one `removed` and one `added` entry.
- Adding, removing, or reordering an in-class definition in a header with repeated signatures renumbers the later ones, so untouched functions show as `changed`.

Collect everything the harness reads, not only your own edit:

```powershell
git status --short
git diff HEAD -- code/
git ls-files --others --exclude-standard code/
git log --oneline origin/main..HEAD -- code/ tests/saveserial/functions.txt code/saveload.cpp
```

The last command shows commits on this branch or on `main` that are not pushed yet, including ones another session made. Then decide, for each change, which case applies:

| Change | Table | Serial |
| --- | --- | --- |
| A tracked function writes, reads, or hashes different values | update | raise |
| A tracked function is added or removed and the saved bytes or checksum change | update | raise |
| A tracked function is added or removed with no effect on the saved bytes or checksum, such as an unused helper | update | keep |
| A tracked function moves, is renamed, or is renumbered, and it still calls the same functions and saves the same bytes | update | keep |
| A tracked function's tokens change without changing the bytes or values, such as a renamed local | update | keep |
| A member's type or order changes in a header | no change | raise by hand |
| Simulation code outside the tracked functions computes different results | no change | raise by hand, or raise `OPENTS` per `ipxgconn.h` |
| Only comments, whitespace, or line endings changed | no change | keep |

Decide the serial from the saved bytes and computed values, not from the hash. If you cannot place a change in this table, stop and investigate before touching the serial or the table.

## 2. Set the serial

`GameVersionSerial` is in `code/saveload.cpp`. Raise it by one in the commit that changes what a `Serialize` function writes or what the simulation computes. Reset it to 0 in the commit that changes the packed project version number.

Raise it once per commit, not once per changed function. Check the line against `git diff HEAD -- code/saveload.cpp` and against `origin/main` before you copy the table: the harness does not read the serial, so a passing run does not prove the serial is right.

## 3. Build and run the harness

The build directory records the source tree it was configured from, and the harness reads that tree's `code/` and that tree's `tests/saveserial/functions.txt`. Use a build directory configured from the worktree you are changing. A build directory from another worktree checks the other tree and its result says nothing about yours. To confirm, read `CMAKE_HOME_DIRECTORY` in `<build-dir>/CMakeCache.txt`.

If no such build directory exists, configure one as `docs/BUILDING.md#configure-and-build` describes. Configuring sets up the whole engine project and stops with an error until the submodules are present, so in a fresh worktree run this first:

```powershell
git submodule update --init --recursive
```

If an older build directory lacks the `SaveSerialTest` target, reconfigure it:

```powershell
cmake -S . -B <build-dir>
```

Build only the harness:

```powershell
cmake --build <build-dir> --target SaveSerialTest --config Debug
```

Run it:

```powershell
<build-dir>\test-bin\Debug\SaveSerialTest.exe
```

A Visual Studio build puts the executable under `test-bin\<config>\`; a single-configuration build such as the Ninja clang-cl build puts it directly in `test-bin\`. Use `Release` in place of `Debug` when only that configuration is built; the hashes are the same in both. The harness compiles no engine sources, so a source edit needs no rebuild after the first build. Rebuild after changing the harness itself.

`ctest --test-dir <build-dir> -C Debug -R saveserial` runs the same cases through CTest.

## 4. Check the generated table before copying

A run whose table matches writes nothing. A run whose table differs prints `save or checksum function(s) differ from`, lists `added`, `changed`, and `removed` entries, and writes the full current table to `<build-dir>\tests\saveserial\functions.txt`. A passing run does not delete an older generated file, and a run that fails in another case writes no table.

Use the generated file only when the run you just made printed the table difference, and its modification time is from that run. Compare it with the tracked one:

```powershell
git diff --no-index -- tests/saveserial/functions.txt <build-dir>\tests\saveserial\functions.txt
```

`git diff --no-index` exits 1 when the files differ; read the output instead of treating the exit code as an error. Each difference must match a change you placed in the step 1 table, and the serial must already match that classification. If an entry changed that you cannot account for, stop: an untracked file, an unpushed commit, a build directory from another tree, or a harness change is involved.

When every difference is accounted for, copy the generated file over the tracked one. Do not merge lines or edit hashes by hand; the whole file is the harness's output.

## 5. Rerun and inspect

Run the harness again. Every case must pass. Then inspect the tracked diff:

```powershell
git diff -- tests/saveserial/functions.txt
```

It must show only the entries you accounted for in step 4.

## Report

Give the build directory, the source tree it was configured from, the configuration, the exact commands, the harness result, each changed table entry with its step 1 classification, and the serial value before and after. If you left a difference unexplained, did not copy the table, or raised the serial or the network ID for a change the harness cannot see, say so.

## Traps

- A passing harness does not mean the serial is right. It cannot see header layout changes or simulation changes outside the tracked functions, and it never reads the serial.
- A missing serial bump still lets the test pass, and builds of the same version then load each other's incompatible saves.
- Another session can raise the serial and rewrite the table on `main` at the same time. After a rebase or pull, check the serial against `origin/main`, raise it once over the incoming value if your change still needs a raise, rerun the harness, and copy its fresh output. Never resolve a `functions.txt` conflict by hand.
- The generated file uses LF and the tracked file checks out as CRLF on Windows. Git may warn about line endings when you copy it; the tracked diff must still show only hash lines.
- `manage.py update` does not write this file.
