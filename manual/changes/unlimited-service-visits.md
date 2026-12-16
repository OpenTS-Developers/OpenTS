---
title: Let hospitals and armories serve unlimited visits when Ammo is unset
category: feature
release: 0.3.0
breaking: true
migration:
- Set `Ammo` to `1` in the `rules.ini` section of each hospital or armory type that should keep a single visit.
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

Hospitals and armories now allow unlimited visits when `Ammo` is omitted or negative. Previously, either setting allowed just one visit.
