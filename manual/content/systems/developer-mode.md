---
title: Developer mode and diagnostics
summary: Keys for testing a mod, such as those that give you money or let you win a mission, how to turn them on, and other tools in a Debug build.
category: tools-diagnostics
keys: []
related:
  - type: using
    id: project-status
---

In developer mode, you can test a mod or a map faster: keys give you money, win a mission or damage a unit, and a window shows what slows the game down.

## Turning it on

Developer mode only exists in a [Debug build](/using/build-and-run/), whose program is called `GameD.exe`. Start it with at least one [option](/using/command-line/). Any option turns developer mode on, for example `-WIN`. If you don't need one, use `PLAYTEST`, which does nothing else:

```text title="Command Prompt"
GameD.exe PLAYTEST
```

Without an option, the keys on this page don't work, and you can't turn them on during the game.

To check whether developer mode is on, press F6, for example in the main menu. The [benchmark window](/systems/developer-mode/#benchmark-window) appears.

## Keys

These keys work during a mission or match. F6 also works in the menus.

| Key | What it does |
| --- | --- |
| Shift+M, Ctrl+M or Alt+M | Gives 10,000 credits to every player, including the AI and all houses of a mission |
| Alt+W | The player wins after the usual short delay. In the campaign, the next mission follows. |
| O or B | Creates an aircraft below the mouse pointer for the player who pressed the key. It is always the AircraftType `ORCA`. Choose a free cell that isn't under the shroud. |
| Delete | Removes the selected unit, or sells the selected building if it can be sold. You have to [free the key](/systems/developer-mode/#delete) first. |
| Shift+Delete | Does 50 damage to the selected unit or building with the warhead `SA`, which your mod has to have. As with any weapon, armor and rank change the damage. |
| F6 | Shows or hides the [benchmark window](/systems/developer-mode/#benchmark-window) |
| M | Turns the [monochrome pages](/systems/developer-mode/#monochrome-pages) on or off |
| `[` or F11, `]` or F12 | Previous and next monochrome page |

If a key does something else, a [hotkey](/formats/keyboard-ini/) uses it. Hotkeys always come first, except for F6.

If your mod has no AircraftType with the ID `ORCA`, don't press O or B, or the game can crash.

:::danger
Don't press `/` in a skirmish or multiplayer match. The game freezes and has to be closed in the Task Manager. To be safe, assign `/` to any [hotkey](/formats/keyboard-ini/).
:::

No key reveals the map. Use a trigger with the action [Reveal all map](/mapping/actions/taction-reveal-all/) instead. The other [fixed controls](/commands/fixed-controls/) of the Debug build don't help either: Insert doesn't let you place a copy of a unit, F4 doesn't reveal anything, and F7 doesn't show any ranges. Avoid Alt+Z. It changes the size of the map without showing more of it, and a saved game keeps the wrong size. In multiplayer, the match can go out of sync.

### Delete

The game assigns Delete to the hotkey [Delete Waypoint](/commands/deletewaypoint/) every time it starts. To use the key for removing units, first give Delete Waypoint another key in the options. You have to do this again after each start of the game.

Select only one unit or building before you press Delete. With several, the wrong one can disappear.

## Multiplayer

In skirmish, you can use all keys from the table. In a match over the network, they only have an effect in the game of the player who presses them. So the keys for money, victory, aircraft, damage and removing units can make the match go [out of sync](/systems/reconnect-dialog/), even if all players press the same one. F6 is safe.

## Benchmark window

This window shows which part of the game takes the most time, for example on a map that runs slowly. Press F6 to open or close it.

At the top are the frames per second of the game (`Logic frames per second`), the number of the current frame, and how many pictures per second are shown (`Presents per second`). The table has one row for each task, such as pathfinding or drawing animations:

| Column | Meaning |
| --- | --- |
| `Frame %` | Share of the time that the whole frame takes |
| `Average` | Average duration of one run, usually in microseconds (`us`) |
| `Samples` | How many times the task ran |

Rows with `not instrumented` are never measured. The last line shows how long the game took to load the rules and the map, in the same unit as the averages.

The values are normally those of the last second. To get an average over a longer time, turn off `Reset every second`, and click `Reset` when the measurement should begin. After 256 runs of a task, newer runs count more than older ones.

## Options for testing

These [command line options](/using/command-line/) help with testing. In a Debug build, each of them also turns developer mode on:

- [`-XH`](/using/command-line/#speed-build): superweapons charge almost immediately, only in a Debug build
- [`-XI`](/using/command-line/#inert): weapons do no damage in skirmish and multiplayer, only in a Debug build
- [`-SEED`](/using/command-line/#seed): the same random results each time, only in a Debug build
- [`-WIN`](/using/command-line/#windowed): runs the game in a window
- [`-MULTIINSTANCE`](/using/command-line/#multiple-instances): starts a second copy of the game
- [`-XC`](/using/command-line/#console-debug): shows the [debug log](/using/debug-logging/) while the game runs. A Debug build normally does this without the option.

## Movies

In developer mode, "Intro / Sneak Peek" in the main menu plays the movies of the [`[Movies]`](/formats/vqa/#registering-a-movie) list, so you can check new ones without a mission. Each click plays one movie, beginning with the last one in the list and going backward. If there are several, the first entry is skipped, and then the last one follows again.

If a click does nothing, the game hasn't found the movie. It has to be [in a MIX archive](/formats/vqa/#finding-the-file). Click again for the next one.

## Assertions

A Debug build checks many things while it runs. If one of these checks fails, a window with three buttons appears:

- `Abort` closes the game and writes a [crash report](/using/crash-reports/). Choose this if you want to report the problem.
- `Retry` is for programmers with a debugger. Without one, the game closes without a report.
- `Ignore` continues the game, which can crash later because of the same problem.

## Menu codes

The classic main menu only appears if the graphical one can't be loaded. Players can type two codes there, even in a Release build:

| Code | What it does |
| --- | --- |
| `PENGO` | Visceroids look different. The version number in the menu then ends with `PG`. |
| `THETEAM` | In skirmish, the game reads the file `tmcj4f.ini` after the rules, so its settings replace them |

Typing a code again turns it off. Opening the LAN menu or restarting the game also turns both off.

## Monochrome pages

These are four pages with internal numbers for a second, monochrome monitor from the time of the original game. They are only visible with this monitor and its driver. The F6 window shows the same timings.

[`-XM`](/using/command-line/#monochrome) or the M key turns the pages on. They show the selected unit or building, its owner, the number of units and other things on the map, and the timings. While they are on, the benchmark window doesn't reset its values every second.
