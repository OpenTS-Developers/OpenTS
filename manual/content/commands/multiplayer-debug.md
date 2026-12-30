---
command_id: launch:multiplayer-debug
---

This helps to find out why a match lags, and whose connection is the problem. Only the player who uses the option sees the numbers.

The left column is about the player's own game. Each other player has a column too, in which these values matter most:

| Text | Meaning |
| --- | --- |
| `Average`, `Max` | How long answers from this player take, in milliseconds |
| `Pcnt lost` | Lost packets in percent |
| Yellow mark below the column | The match is waiting because this player's game is behind |
| Red mark below the column | The match is waiting because orders from this player haven't arrived yet |

The other values are for programmers who work on the [timing of the network code](/systems/network-transport-timing/). In skirmish, there is only the left column.
