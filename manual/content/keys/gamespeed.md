---
key: GameSpeed
summary: Speed of the game, from 0 (fastest) to 6 (slowest).
section: game-options#game-speed
see_also: [ScrollRate, DetailLevel]
when_omitted:
  kind: value
  value: "3"
---

The value sets the number of frames per second:

| Value | In the menu | Missions and skirmish | Multiplayer |
| --- | --- | --- | --- |
| `0` | Fastest | No limit | 60 |
| `1` | Faster | 60 | 45 |
| `2` | Fast | 45 | 30 |
| `3` | Medium | 30 | 20 |
| `4` | Slow | 20 | 15 |
| `5` | Slower | 15 | 12 |
| `6` | Slowest | 10 | 10 |

A multiplayer game is slower than that if the computer of one of the players can't keep up.

Don't use other numbers, or some animations have the wrong speed and the game can crash.
