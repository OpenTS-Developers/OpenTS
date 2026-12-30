---
title: Debug logs and console
summary: Where the debug log is, what to look for in it, how to watch it while the game runs, and what to check before you share it.
category: troubleshooting
source_files:
  - code/dbgprint.cpp
  - code/startup.cpp
  - code/init.cpp
related:
  - type: using
    id: developer-build-troubleshooting
  - type: command
    id: launch:console-debug
---

The game writes a debug log each time it runs. You don't have to turn it on. When you report a problem, send the whole file, because the version and the options are at the beginning.

## Where the log is written

The logs are in the folder `Debug` next to `Game.exe`, or in the folder from [`-USERDIR`](/using/command-line/#user-directory). The name contains the date as day, month and year, and the local time when the game was started:

```text
Debug/DEBUG_17-08-2026_06-00-35.LOG
```

Each run has its own file, with another number at the end if two start in the same second. So the log of a crash still exists after you have started the game again. Look for the one with the time of that run.

When the game starts, it deletes logs that haven't changed for 14 days. Copy a log that you want to keep. A log can be up to 64 MB in size. The game then writes no more lines to it, and the last one begins with `*** Log size limit reached.`

If there is no log, the game can't write to this folder. Use [`-USERDIR`](/using/command-line/#user-directory) to choose another one.

## First lines

The log starts with the version of OpenTS and how it was started:

```text
Version  : OpenTS 0.2.0 (x86 release build)
Commit   : f6842d2c on main (modified)
Committed: 2026-08-17 05:30:39
Started  : 2026-08-17 06:00:35
System   : Windows 10.0.26200
Codepage : ANSI 65001, OEM 437
Options  : -XC
```

| Line | Meaning |
| --- | --- |
| `Version` | `x86` is the Win32 version, `x64` the 64-bit one. After it, `release` or `debug` |
| `Commit` | The exact state of the source code. With `(modified)`, the program was built from code with other changes |
| `System` | Windows 11 also has the number `10.0`, with `22000` or higher after it |
| `Codepage` | Should be `ANSI 65001`. With another number, paths with letters of other languages may not work |
| `Options` | The [command line options](/using/command-line/), or `(none)` |

In the game, press Ctrl+V in the main menu to see the version, the commit, and whether it is a debug or a release build.

## Useful lines

After that, each line normally starts with the time, such as `[06:00:35.412]`. After a crash or an error, start at the end of the file. Otherwise, search for one of these texts:

| Question | Text in the log |
| --- | --- |
| Which folders does the game use? | `[GameDirs]` |
| Has it read [`opents.ini`](/formats/opents-ini/)? | `[DeploymentConfig] Read` |
| Why [doesn't it start](/using/game-data/#missing-files)? | `Failed` |
| Are there [mistakes in INI files](/formats/ini-syntax/#debug-log)? | `INI:` |
| Which [graphics interface](/keys/renderer/) does it use? | `Video: renderer is` |
| Why is there no sound? | `Audio:` |
| Why does a [dialog](/systems/ui-files/#errors) look wrong or not open? | `UI:`, `UI error:`, `UI warning:` |

Not every missing file is in the log. For example, it doesn't mention [sounds](/formats/sound-ini/#debug-log) that don't exist, and the names after `Init Secondary Mixfiles.....` include some archives that the game hasn't found.

## Opening the console

The console is a window that shows the log while the game runs. Start the game with [`-XC`](/using/command-line/#console-debug) to open it:

```text title="Command Prompt"
Game.exe -XC
```

If the game closes immediately because of a wrong option, `-XC` also shows the reason. Debug builds normally open the console automatically. In a debug build, [`-XP`](/using/command-line/#event-debug) also adds the orders that this computer sends in a multiplayer match to the log.

The console shows the last 4,000 lines or so. Older ones are only in the file. You can't close its window, because that would end the game too. Close the game instead.

## Before sharing a log

Read a log before you publish it. It can contain:

- the names of players in multiplayer matches
- their network addresses
- paths of folders on your computer, which can include the name of your Windows account

The same applies to [out-of-sync reports](/using/out-of-sync-reports/), which contain names but no addresses, and to [crash reports](/using/crash-reports/#before-sharing-a-folder).
