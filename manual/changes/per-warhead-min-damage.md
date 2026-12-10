---
title: Let a warhead set its own minimum damage
category: feature
release: 0.3.0
targets:
- type: key
  id: MinDamage
  scope: warheadtype
  effect: added
- type: system
  id: warheads
  effect: changed
- type: system
  id: power
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- ZivDero
---

A warhead type's `rules.ini` section can set `MinDamage` to give hits from that warhead their own floor. A higher value raises the least strength a close hit takes; a warhead that sets no value keeps the `[CombatDamage]` `MinDamage` in force, and a negative value does the same.

The [low-power damage tick](/systems/power/#the-structure-damage-tick) takes its floor from the warhead `C4Warhead` names, so a value set there changes how much each tick takes.

Credits to ZivDero for the original Vinifera implementation.
