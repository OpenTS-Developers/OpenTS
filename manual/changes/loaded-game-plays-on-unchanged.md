---
title: Fix games continuing differently after loading a save
category: fix
release: 0.3.0
targets:
- type: format
  id: save-games
  effect: changed
credit:
- EJ
---

After loading, a game could continue differently than without saving, even if everyone gave the same commands. It used other random numbers, Tiberium grew and spread in a different order, and units could take another path of the same length. Hover units and aircraft that were falling because of an [ion storm](/systems/ion-storms/#units) spun differently. Now a saved game keeps all of this.
