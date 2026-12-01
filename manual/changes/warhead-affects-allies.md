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
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- CCHyper
---

`AffectsAllies=no` in a WarheadType's `rules.ini` section stops that warhead from taking strength off structures, vehicles, infantry and aircraft whose owner counts the damage's source as an ally. Forced damage and healing from an allied source are discarded as well, while the blast's other effects still happen. The key is `yes` by default, so existing warheads behave as before.

CCHyper is credited for the Vinifera implementation this follows.
