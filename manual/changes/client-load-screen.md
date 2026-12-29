---
title: Allow clients to set the picture of the loading screen
category: feature
release: 0.2.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
- Rampastring
- CCHyper
---

`CustomLoadScreen` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/#display) sets the picture that is shown while the map loads. Otherwise, the game chooses one by the side of the player and the size of the screen. It also does that if the file doesn't exist.

`CustomLoadScreenPos` sets the position of the progress bars, counted from the top left corner of the picture. Both numbers have to be above `0`. The picture is in the center of the screen, so the same position works with every resolution.
