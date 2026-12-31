---
title: Fix players not being able to undeploy buildings onto Tiberium and bridges
category: fix
release: 0.3.0
targets:
- type: key
  id: UndeploysInto
  effect: changed
- type: system
  id: deploying
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

To [undeploy](/systems/deploying/#undeploying) a building, players had to click a cell on which it could have been built. Now they can click any cell that the vehicle can enter, such as Tiberium, a slope or a bridge. The cursor also no longer reveals hidden enemies.

JoyfulShush is credited for the Vinifera fix that this follows.
