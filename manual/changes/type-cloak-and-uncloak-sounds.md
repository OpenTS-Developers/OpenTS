---
title: Allow units and buildings to have their own cloak and uncloak sounds
category: feature
release: 0.3.0
targets:
- type: key
  id: CloakSound
  scope: aircrafttype
  effect: added
- type: key
  id: UncloakSound
  effect: added
- type: system
  id: cloaking
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: 
- JoyfulShush
- CCHyper
- tomsons26
---

[`CloakSound`](/keys/cloaksound/#scope-aircrafttype) on a unit or building replaces the global sound when it starts to cloak, and [`UncloakSound`](/keys/uncloaksound/) when it starts to uncloak. Set both, because without an `UncloakSound` the global `CloakSound` is used.

CCHyper and tomsons26 wrote the Vinifera feature that this is based on.
