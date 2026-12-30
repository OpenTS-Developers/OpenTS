---
title: Fix missions ending by themselves after a click on the window's close button
category: fix
release: 0.3.0
targets:
- type: system
  id: campaign-progression
  effect: changed
credit:
- ZivDero
---

If the player tried to close the game window on the screens after a mission, or while the game asked whether to play it again, nothing happened at first. But the next mission then ended by itself after as much game time as the last one had taken. Now it goes on. The window still can't be closed on these screens.
