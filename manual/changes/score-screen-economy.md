---
title: The economy on the score screen shows how much each player has spent
category: fix
release: 0.2.0
targets:
- type: system
  id: multiplayer-score-screen
  effect: changed
credit:
- Rampastring
- ZivDero
---

The [Economy column](/systems/leaving-a-match/#score-screen) now shows the credits that a player has spent, as a percentage of the highest amount that a player spent. Before, it compared what a player still had at the end with everything that this player ever had. So a player who had lost everything got 0, and one who had built little but lost nothing got 100.

The numbers next to the bars are now exact in all columns. The one next to the longest bar was too low, so the economy of the player who had spent the most could be 99.
