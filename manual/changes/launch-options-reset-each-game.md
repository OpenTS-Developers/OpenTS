---
title: Fix menu games using options from a save that was loaded before
category: fix
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
---

If a player loaded a save and then started a game from the menu, this game still had these [launch options](/formats/spawn-ini/#game-options) of the save: `CoachMode`, `BuildOffAlly`, `AutoDeployMCV`, `AttackNeutralUnits`, `ScrapMetal`, `SharedControl` and `AutoSurrender`. Only a launch file or a save can set them. Now they are all off in a game from the menu, so the AI takes over the base of a player who leaves.
