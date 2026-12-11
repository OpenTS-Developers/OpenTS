---
title: Let a warhead spare allies
category: feature
release: 0.3.0
targets:
- type: key
  id: AffectsAllies
  effect: added
- type: system
  id: warheads
  effect: changed
- type: system
  id: laser-fences
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- CCHyper
---

Set `AffectsAllies=no` in a warhead's section in `rules.ini` to spare the attacker's own structures, vehicles, infantry and aircraft, and those of houses it considers allies. The setting also blocks healing and forced damage to those objects.

CCHyper is credited for the Vinifera implementation this follows.
