---
title: Allow aircraft to have their own reload time
category: feature
release: 0.3.0
targets:
- type: key
  id: ReloadRate
  scope: aircrafttype
  effect: added
- type: system
  id: repair
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- CCHyper
---

[`ReloadRate`](/keys/reloadrate/#scope-aircrafttype) on an aircraft sets how long it needs to reload one round on a building with `UnitReload=yes`, in minutes at 15 fps. Without it, or with `0`, the value from `[General]` is used.

CCHyper wrote the Vinifera feature that this is based on.
