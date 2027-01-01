---
command_id: launch:tournament-time
---

`-TIME=30` ends the match after 30 minutes at 15 fps. At a higher game speed, these pass faster. The option works in LAN games and in matches that a [client](/formats/spawn-ini/) starts, but not in skirmish, missions or replays.

When the time is up, the player with the highest [score](/systems/leaving-a-match/#score-screen) wins, and all others lose, even allies of the winner. The winner can also be an AI player or somebody who was already defeated. If several players have the highest score, only one of them wins.

- The score screen can show other scores and winners, because it puts players who weren't defeated first.
- All players have to use the same number. Otherwise, the match only ends for those with the option, each after their own time.
- Don't use it in a match with [observers](/systems/observers/), or the wrong player can win.
- Don't use it when you load a saved match, or the match can end immediately.
- The game doesn't start if you combine `-TIME` with [`-LAUNCH=`](/using/command-line/#launch).
