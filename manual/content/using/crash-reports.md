---
title: Crash reports
summary: What to send when the game crashes, what the files of the report contain, and why there may be no report.
category: troubleshooting
source_files:
  - code/except.cpp
  - code/startup.cpp
  - code/init.cpp
related:
  - type: using
    id: debug-logging
  - type: command
    id: launch:exception-test
---

When the game crashes, it writes a report into a new folder and shows a window with the name of this folder. **To report the crash, send the whole folder,** and say what you did before it happened. [Project status](/using/project-status/#reporting-a-problem) has the address.

The folder is in `Exceptions` next to `Game.exe`, even if the game was started with [`-USERDIR`](/using/command-line/#user-directory). Its name contains the date as year, month and day, and the local time:

```text
Exceptions/exception-20260817-061945-7420/
```

When the game starts, it deletes these folders if they haven't changed for 30 days, so copy a report that you want to keep.

## Files

| File | Contents |
| --- | --- |
| `except.txt` | The report as text |
| `minidump.dmp` | The state of the game for a debugger, such as Visual Studio |
| `debug-tail.log` | The end of the [debug log](/using/debug-logging/), up to 256 KB |
| `fulldump.dmp` | All of the game's memory. Only written by the button `Save full dump` |

One of these files can be missing. The end of `except.txt` shows whether `minidump.dmp` and `debug-tail.log` were written.

If the game can't create the folder, the files are directly next to `Game.exe`.

## Crash window

The window `OpenTS - fatal error` shows the report and has three buttons:

- `Save full dump` writes `fulldump.dmp`. This file can be very large, so only do it if a developer asks for it. Wait until the button says `Dump saved`, or `Dump failed` if it didn't work.
- `Debug` is for developers. If you have attached a debugger since the window opened, the game stops in it. Otherwise, the game closes.
- `Quit` closes the game. The report has already been written.

## Reading the report

These parts of `except.txt` show the most:

| Part | Contents |
| --- | --- |
| `Version` | Version of OpenTS. Unless it is a release, normally also the commit |
| `Command line` | The options that the game was started with |
| `Exception` | What went wrong. If the game itself found the error, `Code` is `OPENTS_FATAL_ERROR` and `Message` says what it is |
| `Crash site` | The function in which it happened |
| `Call stack` | The functions that led there. The latest one is first |

The rest is for developers.

## Function names

To get the names of functions and the line numbers of the source code in the report, keep `Game.pdb` next to `Game.exe`, or `GameD.pdb` next to `GameD.exe`. Both files have to be from the same build. `Game.pdb` is in the zip of each release, so don't delete it.

Without the file, the line `Symbols` at the start of the report normally says `no matching symbol file was found for the executable`, and there are only addresses, such as `Game.exe+0x1A2B3C`. Send such a report too. Developers can find the functions with the right `Game.pdb`.

## Missing reports

There is no crash report in these cases:

- The game doesn't react anymore, or you have closed it in the Task Manager.
- It shows a [message at the start](/using/game-data/#startup-errors), such as `Failed to initialize. Please reinstall.`, and closes. Send the [debug log](/using/debug-logging/) instead.
- It can't write to `Exceptions` or to the folder with `Game.exe`. Move the game to a folder where it can.
- A debugger was attached. It gets the crash instead.

If writing takes longer than a minute, the game closes without a window, and the report can be incomplete.

To test whether reports are written, make the game crash with [`-EXCEPTIONTEST=av-read`](/using/command-line/#exception-test).

If a program has started the game with a [launch request](/formats/launch-request/), it normally gets the path of the folder in the [result file](/formats/launch-request/#result-file), if it asked for one. With a [map picture](/formats/picture-ini/), the game shows no window after a crash.

## Before sharing a folder

A crash report can contain personal data:

- `except.txt` has the path of the game and its options, which can include the name of your Windows account.
- `debug-tail.log` can have the names and network addresses of [other players](/using/debug-logging/#before-sharing-a-log).
- `minidump.dmp` and `fulldump.dmp` have parts of the game's memory, or all of it. You can't read them as text, so if you don't want to publish them, offer to send them to a developer directly.
