---
title: Replays
summary: "How to watch a recorded match: the bar with the controls, the speeds, the hotkeys, and what happens at the end."
category: multiplayer-networking
keys: []
related:
  - type: format
    id: spawn-ini
  - type: format
    id: launch-request
  - type: command
    id: launch:replay
  - type: command
    id: launch:verify-replay
  - type: command
    id: ReplayPause
  - type: command
    id: ReplayStep
  - type: command
    id: ReplayBar
  - type: system
    id: observers
  - type: system
    id: game-options
---

The game [records](/formats/spawn-ini/#replays) the skirmish and multiplayer matches that a client starts. To watch a replay, start the game with [`-REPLAY=<file>`](/using/command-line/#replay), or let the client do it with a [launch request](/formats/launch-request/#replay) or [`spawn.ini`](/formats/spawn-ini/#replays).

A replay shows what the player who recorded it could see. While you watch, you can scroll, select one unit at a time and open the [diplomacy panel](/systems/chat/#diplomacy-panel), but not give orders or write messages.

## Replay bar

The bar at the bottom of the map shows the current time and the length of the match, both at normal speed. It has these buttons:

| Button | What it does |
| --- | --- |
| `-` and `+` | Choose the next lower or higher [speed](/systems/replays/#speed) |
| `1x` | Shows the current speed. Click it to go back to `1x` |
| Pause, Play | Pauses or continues the replay |
| Hide | Hides the bar. Show Replay Bar in the [options menu](/systems/replays/#options-menu) brings it back |

You can't jump to another time.

## Speed

The speeds are `0.5x`, `1x`, `2x`, `4x`, `8x` and `Max`, which is as fast as the computer can. `1x` is as fast as the match was, or 60 frames per second if its [game speed](/systems/game-options/#game-speed) had no limit.

Above `2x`, there are no sound effects and no EVA. The music can still be heard.

## Hotkeys

| Hotkey | Key | What it does |
| --- | --- | --- |
| [Pause Replay](/commands/replaypause/) | Space | Pauses or continues the replay |
| [Next Replay Frame](/commands/replaystep/) | None | Pauses the replay. If it is already paused, plays a single frame |
| [Toggle Replay Bar](/commands/replaybar/) | None | Hides or shows the bar |
| [Increase Game Speed](/commands/increasegamespeed/), [Decrease Game Speed](/commands/decreasegamespeed/) | From [`keyboard.ini`](/formats/keyboard-ini/) | Choose the next higher or lower speed |

Unless you give Pause Replay another key, Space pauses a replay even if it is the hotkey of something else.

## Options menu

Escape or "Options" at the top pauses the replay and opens a menu with Game Controls, Hide Replay Bar, Leave Replay and Resume Replay. Game Controls shows the game speed of the match, but it can't be changed there.

A replay also pauses while another program is in front, unless [`SimulateWhileUnfocused`](/keys/simulatewhileunfocused/) is `yes`.

## End

The replay stops at its last frame, even if somebody has won. You can still look around on the map. To close the game, choose Leave Replay in the options menu.

A replay can turn out differently than the match, for example if the map or the rules have changed since then. The game then shows "From here on, the replay is different from the match." and continues.
