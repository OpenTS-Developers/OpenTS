---
title: Hospitals and armories without Ammo work without a limit
category: feature
release: 0.3.0
breaking: true
migration:
- Set `Ammo=1` in `rules.ini` on each hospital and armory that should still work only once.
targets:
- type: key
  id: Ammo
  effect: changed
- type: key
  id: Hospital
  effect: changed
- type: key
  id: Armory
  effect: changed
- type: system
  id: repair
  effect: changed
- type: system
  id: veterancy
  effect: changed
credit:
- JoyfulShush
---

Without [`Ammo`](/keys/ammo/), or with a negative number, a hospital or armory can now heal or promote any number of infantry units. Before, it could only do it once.
