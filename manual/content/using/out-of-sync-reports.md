---
title: Out-of-sync reports
summary: Which files to send when a multiplayer match goes out of sync, and how to find the cause in them.
category: troubleshooting
source_files:
  - code/syncreport.cpp
  - code/syncrec.cpp
  - code/syncrechook.cpp
  - code/queue.cpp
  - code/statehash.cpp
related:
  - type: using
    id: debug-logging
  - type: using
    id: crash-reports
  - type: system
    id: reconnect-dialog
---

When a multiplayer match goes [out of sync](/systems/reconnect-dialog/#out-of-sync-games), the game writes a report on the computer of each player who notices it. You don't have to turn anything on.

It also writes one when a [replay](/using/command-line/#replay) plays out differently than the recorded match.

## Reporting a problem

One report alone doesn't show what is different. **Send the reports of at least two players who saw each other as `Desynced`,** together with their [debug logs](/using/debug-logging/). Reports of players whose games were the same don't show the problem.

The reports are in the folder `Debug`, like the [debug log](/using/debug-logging/#where-the-log-is-written). It is next to the program, or in the folder from [`-USERDIR`](/using/command-line/#user-directory). If the game can't create this folder, the reports are next to `Game.exe`, as `SYNC0.TXT`, `SYNC1.TXT` and so on.

```text
Debug/SYNC_H0_02-09-2026_18-42-07_F1530.LOG
```

The name contains the number of the player's house (`H0`), the date as day, month and year, the local time, and the frame when the report was written (`F1530`). Each computer writes at most three reports per match. Loading a saved game resets the count. Reports older than 30 days are deleted when the game writes a new one.

A report contains the names of all players, even if the match hides them, but no network addresses. The debug log can contain addresses too, so read both before you publish them.

## Comparing reports

First make sure that two reports are about the same problem: the time, the players and the frame have to fit. These lines help too:

| Line | What to compare |
| --- | --- |
| `Release Build:` | Has to be the same. Otherwise the players had different versions |
| `Seed:` | Normally the same in all reports of a match, unless a client has loaded a saved game |
| `Session identity:` | Normally the same. In a match started by a client, it can also be different because the launch files have different options |
| `Offending event from <name>:` | The player whose result was different. There is one for each of them |
| `Checked frame:` | The frame whose results were different. It is earlier than the one in the file name |

Then compare these sections, for example with a program that shows the differences between two text files:

1. `Start state checksums` is what the players had [loaded at the start](/using/out-of-sync-reports/#different-files). If it is different, compare their files first. After loading a saved game, it only says `No start state was recorded for this game.`
2. `Frame checksum ring` has the results of the last 256 frames. Look for the oldest frame that is different. The cause can be even earlier, because the game doesn't compare everything. For example, it doesn't compare the health of units and buildings.
3. `Heap checksums` shows what is different at the time of the report. After a table of all lists, it has a section for most of them, such as `--- Units ---`, with a line for each type or for each unit, building and so on. The first line that is different in a section shows the name of the type or the `ID` of the unit. The lines after it usually differ too, because each checksum includes the lines above it.

## Different files

If a match ends with [`Scenarios don't match.`](/systems/reconnect-dialog/#scenarios-dont-match), there is no report. Compare the debug logs of two players instead. At the start of each match, the log has the line `Start state hash:`, followed by a line for each part of the game. The parts that are different show which files to check:

| Part | Files |
| --- | --- |
| `Scenario` | Map, and the match options |
| `Rules` | `rules.ini`, and the rules in the map |
| Lists of types, such as `UnitTypes`, `Weapons` or `AnimTypes` | `rules.ini`, `art.ini`, and the rules in the map |
| `TaskForces`, `TeamTypes`, `ScriptTypes`, `AITriggerTypes` | `ai.ini` and the map |
| `TagTypes`, `TriggerTypes`, `Actions`, `Events` | Map |
| `IsometricTileTypes` | INI file of the theater, such as `temperat.ini`, and its tiles |
| `Cells` | Map, and the tiles of the theater |
| Units and buildings on the map, such as `Units`, `Buildings` or `Terrains` | Map, and the match options |

The other rules files, such as `firestrm.ini` and `mplayer.ini`, count as `rules.ini` here, and `artfs.ini` and `aifs.ini` as `art.ini` and `ai.ini`.

After the message, the log also has the sections with a line for each type, as in `Heap checksums`. The first line that is different is the type to look at. In the sections `Scenario` and `Rules`, a line stands for a group of settings, such as `waypoints` or `[IQ]`.

In a match that continues from a saved game, these lines are only written if the players have different saves.

## Histories

These sections are for developers. They list what happened in the last frames, newest first: `Random draws`, `Facing assignments`, `Target assignments`, `Mission orders`, `Animation creations` and `Executed events`. `Queued events` is normally empty. Each list has a limit, for example the last 4,096 random draws or 512 animations.

Start at the oldest frame that is different in `Frame checksum ring`, and look for the first difference around it, also in the frames before. These can differ even if the match is in sync:

- random draws marked with `N`, such as `NR`, which are for sounds and other effects that only one player gets. Compare those marked with `C`
- the number after `facing=`
- animations with `(local only)`

Except for events, each line ends with the place in the code that caused it, such as `+0012ab34`. It is only the same for two players if they use the same build. In 32-bit builds, `map` is the address to look for in the `.map` file. If the `.pdb` file is next to the game, the name of the function is added, usually with the line. `extern:` normally means that the call came from outside the game, so the address can't be compared.

## Testing

To get reports without a real problem, start the game with [`-DESYNCTEST=<frame>`](/using/command-line/#desync-test) on one of the computers. At this frame, the match goes out of sync, and the players get a report. Use a number of 256 or more, such as `2520`.

It only works for frames in which the computers compare their results, which are the multiples of `FrameSendRate:` in the report. This number can change during a match, but `2520` fits all of them.
