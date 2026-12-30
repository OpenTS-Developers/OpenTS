---
title: Fix crashes without the countries Neutral and Special
category: fix
release: 0.3.0
targets:
- type: system
  id: countries
  effect: changed
credit:
- ZivDero
- CCHyper
- tomsons26
---

Skirmish and multiplayer games crashed if a mod had removed one of these [countries](/systems/countries/#neutral-countries). Now the game adds the missing country itself, so maps keep their civilian buildings.

CCHyper and tomsons26 are credited for fixing these crashes in Vinifera first.
