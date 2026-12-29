---
title: Add aircraft spawners
category: feature
release: 0.3.0
targets:
- type: key
  id: MaxRandomSpawnOffset
  effect: added
- type: key
  id: Spawner
  effect: added
- type: key
  id: SpawnLogicRate
  effect: added
- type: key
  id: SpawnRegenRate
  effect: added
- type: key
  id: SpawnReloadRate
  effect: added
- type: key
  id: Spawns
  effect: added
  scope: aircrafttype
- type: key
  id: SpawnsNumber
  effect: added
- type: key
  id: SpawnSpawnRate
  effect: added
- type: system
  id: aircraft-spawners
  effect: added
credit: [mvdhout1992, ZivDero]
---

An infantry, vehicle, aircraft or structure type can now carry aircraft of its own. `Spawns=` and `SpawnsNumber=` choose them, and firing a weapon with `Spawner=yes` sends them at the target. They return to rearm when they run out of ammunition, and lost ones are replaced.

The keys follow Vinifera.
