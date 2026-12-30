---
title: Fix the options menu opening late in multiplayer
category: fix
release: 0.3.0
targets:
  - type: command
    id: Options
    effect: changed
credit:
  - ZivDero
---

In multiplayer, the options menu only opened after the same delay as a command to a unit. With a slow connection, this was noticeable. Now it opens immediately.

While the game waits for another player, the menu still only opens when the match goes on.
