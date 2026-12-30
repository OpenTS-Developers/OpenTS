---
title: Fix a crash of the random map generator with fewer than four countries
category: fix
release: 0.3.0
targets:
- type: system
  id: map-generation
  effect: changed
credit:
- ZivDero
- CCHyper
- tomsons26
---

The game crashed if a mod had fewer than four [countries](/systems/countries/). The generator now sets up the countries that the mod has.

CCHyper and tomsons26 are credited for the Vinifera fix that this follows.
