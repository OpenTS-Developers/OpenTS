---
key: CompEasyBonus
summary: Makes the AI one difficulty level harder in games with more than one human player.
section: difficulty#skirmish-and-multiplayer
when_omitted:
  kind: value
  value: "yes"
---

Set it to `no` if the AI should always play at the level that was chosen.

[Observers](/systems/observers/) are human players too, so a single player with an observer also gets the harder AI. An AI with its own difficulty level in `[HouseHandicaps]` of a [launch file](/formats/spawn-ini/#ai-players) isn't affected.
