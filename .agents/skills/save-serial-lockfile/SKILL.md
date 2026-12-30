---
name: save-serial-lockfile
description: Use when an OpenTS change touches a save or checksum function (a Serialize function, a function taking SaveStreamClass, Compute_CRC, Compute_Game_CRC, Object_CRCs, Add_CRC, Put_All, Get_All, or the SERIALIZE_BIT macro), when a change alters the save layout or what the simulation computes, when tests/saveserial/functions.txt may be stale, or when the saveserial test fails. Classifies the change, sets GameVersionSerial, runs the harness, verifies that only intended hashes changed, and replaces functions.txt.
---

# Test and update the save-serial lockfile

`tests/saveserial/functions.txt` has a hash for each function in `code/` that saves something or computes a checksum. The test `saveserial` reads the source code, compares the hashes, and fails if one is different. Comments, whitespace and line endings don't matter.

The test reminds you to think about `GameVersionSerial`, but it can't decide for you:

- If the simulation computes something else, the serial has to be raised even if no hash changed.
- If a hash changed but the saved bytes and the computed values are the same, the serial stays as it is.
- The test never reads the serial. If you forget to raise it, the test still passes, and builds of the same version load each other's saves although they don't fit.

Read these first:

- [Versions](../../../docs/SAVE-FORMAT.md#versions) in `docs/SAVE-FORMAT.md` for the rules of the serial and the functions that the test looks at
- [Configure and build](../../../docs/BUILDING.md#configure-and-build) in `docs/BUILDING.md`
- the comment above `OPENTS` in `code/ipxgconn.h`, if you change a packet of the global channel, the event table, or what a network game computes. The first such change since the last release raises this product ID as well

## 1. Decide what changed

Collect everything that the test sees, not only your own changes. It reads all `.cpp`, `.h`, `.hh` and `.hpp` files under `code/`, even if they aren't in Git:

```powershell
git status --short
git diff HEAD -- code/
git ls-files --others --exclude-standard code/
git log --oneline origin/main..HEAD -- code/ tests/saveserial/functions.txt code/saveload.cpp
```

The last command shows commits that aren't in `origin/main` yet. They can be from another session.

Then find each change in this table:

| Change | `functions.txt` | Serial |
| --- | --- | --- |
| A function writes, reads or hashes different values | update | raise |
| A function was added or removed, and the saved bytes or the checksum change | update | raise |
| A function was added or removed, but nothing changes in the saved bytes or the checksum, such as an unused helper | update | keep |
| A function was moved, renamed or renumbered, but it still calls the same functions and saves the same bytes | update | keep |
| The code of a function looks different, but the bytes and values are the same, such as after renaming a local variable | update | keep |
| The type or order of members changed in a header | no change | raise |
| Other code of the simulation computes different results | no change | raise. Check if `OPENTS` has to be raised as well |
| Only comments, whitespace or line endings changed | no change | keep |

Look at the saved bytes and the computed values to decide, not at the hash. If a change doesn't fit into the table, find out what it does before you go on.

A line in `functions.txt` consists of the hash, the file and the signature. Some changes show up in more lines than you expect:

- If a function moves to another file or its signature changes, even by renaming a parameter, one line is `removed` and one is `added`.
- Functions inside a class have no class name in their signature. If a header has the same signature more than once, the test numbers them with ` #2`, ` #3` and so on. Adding, removing or moving one of them changes the numbers of those after it, so they are shown as `changed`.

## 2. Set the serial

`GameVersionSerial` is in `code/saveload.cpp`. Raise it by one in the commit that changes the saved data or the simulation, no matter how many functions changed in it. Set it to 0 in a commit that changes the version of OpenTS.

Check with `git diff HEAD -- code/saveload.cpp` and `origin/main` that it was raised exactly once. The test doesn't check this.

## 3. Build and run the test

A build folder belongs to the source folder from which it was configured, and the test reads the code of that folder. In a worktree, use a build folder that was configured there. `CMAKE_HOME_DIRECTORY` in its `CMakeCache.txt` shows the source folder.

If there is none, get the submodules first, and then configure one as `docs/BUILDING.md` says:

```powershell
git submodule update --init --recursive
```

Build only the test, and run it:

```powershell
cmake --build <build-dir> --target SaveSerialTest --config Debug
<build-dir>\test-bin\Debug\SaveSerialTest.exe
```

- If the target doesn't exist, configure the folder again with `cmake -S . -B <build-dir>`.
- With Ninja, the program is directly in `test-bin\`.
- `Release` works as well, and the hashes are the same.
- After a change in `code/`, you don't have to build the test again. It reads the files when it runs. Only build it again if you changed the test itself.
- `ctest --test-dir <build-dir> -C Debug -R saveserial` runs the same test.

If the hashes are different, the test shows `save or checksum function(s) differ from`, followed by the `added`, `changed` and `removed` lines, and writes a new table to `<build-dir>\tests\saveserial\functions.txt`.

## 4. Compare and copy the new table

Only use the new table if the last run showed the message above, and the time of the file is from this run. A run that passes, or fails for another reason, leaves an older file there.

```powershell
git diff --no-index -- tests/saveserial/functions.txt <build-dir>\tests\saveserial\functions.txt
```

This command returns 1 if the files are different. That isn't an error.

Each difference must belong to a change from step 1, and the serial must already be right. If you can't explain a line, stop. It can come from a file that isn't in Git, a commit that isn't pushed, a build folder of another worktree, or a change in the test itself.

Then copy the new file over the old one. Never edit or merge its lines by hand. Git may show a warning about line endings, because the new file has LF.

## 5. Run it again

Run the test again. Everything has to pass. Then check that only the expected lines changed:

```powershell
git diff -- tests/saveserial/functions.txt
```

If you rebase or pull and `main` has raised the serial in the meantime, raise it once more from the new value if your change needs it, run the test, and copy its new table. Never solve a conflict in `functions.txt` by hand.

## Report

Say:

- which build folder, source folder and configuration you used, and the exact commands
- the result of the test
- each line that changed, and its row in the table of step 1
- the serial before and after, and the product ID if you changed it
- anything that you couldn't explain or didn't do, and if you raised a number for a change that the test can't see
