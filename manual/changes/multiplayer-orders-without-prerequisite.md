---
title: Fix cameos that did nothing in multiplayer after a prerequisite was lost
category: fix
release: 0.3.0
targets:
- type: key
  id: RecheckPrerequisites
  effect: changed
- type: system
  id: sidebar
  effect: changed
credit:
- ZivDero
---

With `RecheckPrerequisites=no`, the default, units and buildings stay on the sidebar when the player loses a [prerequisite](/systems/production/#prerequisites). In multiplayer, clicking them had no effect. Now they can be ordered, as in missions and skirmish, as long as the player has a factory for them.
