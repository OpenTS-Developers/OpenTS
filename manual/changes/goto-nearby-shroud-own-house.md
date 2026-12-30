---
title: Fix Goto nearby shroud using the player's shroud instead of the team's
category: fix
release: 0.2.0
targets:
- type: mission
  id: TMISSION_GOTO_SHROUD
  effect: changed
credit: [ZivDero]
---

With the team mission [Goto nearby shroud](/mapping/missions/tmission-goto-shroud/), a team now goes to cells that its own house hasn't explored. Before, it went to what the player at the computer hadn't explored. In multiplayer, the team could go to a different place on each computer, and the game went out of sync.
