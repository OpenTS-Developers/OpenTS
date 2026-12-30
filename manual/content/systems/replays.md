---
title: Replays
summary: "How to watch a recorded match: the speeds and the hotkeys."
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
  - type: system
    id: observers
  - type: system
    id: game-options
---

The game [records](/formats/spawn-ini/#replays) the skirmish and multiplayer matches that a client starts. To watch a replay, start the game with [`-REPLAY=<file>`](/using/command-line/#replay), or let the client do it with a [launch request](/formats/launch-request/#replay) or [`spawn.ini`](/formats/spawn-ini/#replays).

A replay shows what the player who recorded it could see. While you watch, you can scroll, select units and open the [diplomacy panel](/systems/chat/#diplomacy-panel), but not give orders or write messages.

## Speed

The speeds are `0.5x`, `1x`, `2x`, `4x`, `8x` and `Max`, which is as fast as the computer can. `1x` is as fast as the match was, or 60 frames per second if its [game speed](/systems/game-options/#game-speed) had no limit.

Above `2x`, there are no sound effects and no EVA. The music can still be heard.

## Hotkeys

| Hotkey | Key | What it does |
| --- | --- | --- |
| [Pause Replay](/commands/replaypause/) | Space | Pauses or continues the replay |
| [Next Replay Frame](/commands/replaystep/) | None | Pauses the replay. If it is already paused, plays a single frame |
| [Increase Game Speed](/commands/increasegamespeed/), [Decrease Game Speed](/commands/decreasegamespeed/) | From [`keyboard.ini`](/formats/keyboard-ini/) | Choose the next higher or lower speed |

Unless you give Pause Replay another key, Space pauses a replay even if it is the hotkey of something else.
