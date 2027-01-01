---
title: Fix the client's loading screen missing after a loaded mission is restarted
category: fix
release: 0.2.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit: [ZivDero]
---

Saved games now contain the file name of the picture and the position of the bars from `CustomLoadScreen` and `CustomLoadScreenPos` in [`spawn.ini`](/formats/spawn-ini/#display). If the player loads the saved game and restarts the mission, the picture appears again, as long as the file is still there. This works even if the player started the current session without `spawn.ini` or without specifying a picture in it. Before, the game showed its own loading screen.

This only works for the first restart after loading.
