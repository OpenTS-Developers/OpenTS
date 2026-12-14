---
title: Give aircraft types their own reload rate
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

An aircraft type can now set `ReloadRate=` in its `rules.ini` section to choose how long it waits between ammunition points while docked at a `UnitReload=yes` building. A positive value replaces the global `[General]` `ReloadRate` for that type; zero or a negative value uses the global value. The value is a fraction of a minute, multiplied by 900 frames and truncated.

CCHyper is credited for the original Vinifera implementation.
