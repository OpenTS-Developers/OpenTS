---
key: Color
scope: multiplayer-settings
label: Multiplayer settings
summary: Color that is selected when the player opens the menu for a skirmish or LAN game, from 0 to 7.
section: game-options#player-profile
see_also: ["Handle", "Side"]
when_omitted:
  kind: value
  value: "0"
---

Each of the eight colors uses a fixed entry in [`[Colors]`](/formats/rules-registries/#colors) of the rules, counted from the top:

| Value | Color in the menu | Entry in `[Colors]` |
| --- | --- | --- |
| `0` | Gold | 2nd |
| `1` | Red | 11th |
| `2` | Blue | 24th |
| `3` | Green | 37th |
| `4` | Orange | 14th |
| `5` | Sky blue | 28th |
| `6` | Purple | 20th |
| `7` | Pink | 17th |

Add new entries to `[Colors]` at the end and don't remove any of the first 37. Otherwise players can have a different color in the game than in the menu, or the game can crash.

If another player already has the color, the player joining the LAN game gets a different one, which is then saved here.
