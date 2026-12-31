---
title: Fix the play time counting while the game is paused in the background
category: fix
release: 0.3.0
targets:
- type: key
  id: SimulateWhileUnfocused
  effect: changed
credit:
- ZivDero
---

If a mission or skirmish game was paused because [another program was in front](/keys/simulatewhileunfocused/), its play time went on. The score and diplomacy screens then included this time. Now the play time stops during the pause, as it does while a menu is open in the game.
