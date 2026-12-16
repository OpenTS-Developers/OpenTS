---
title: Set the reload interval for each aircraft type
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

An aircraft type can now override the global reload interval at `UnitReload=yes` buildings. Set `ReloadRate` to a positive number of minutes in the aircraft type's `rules.ini` section.

CCHyper implemented the original feature in Vinifera.
