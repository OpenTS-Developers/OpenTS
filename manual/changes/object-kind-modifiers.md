---
title: Add warhead damage modifiers for each kind of object
category: feature
release: 0.3.0
targets:
- type: key
  id: InfantryModifier
  effect: added
- type: key
  id: VehicleModifier
  effect: added
- type: key
  id: AircraftModifier
  effect: added
- type: key
  id: BuildingModifier
  effect: added
- type: key
  id: TerrainModifier
  effect: added
- type: system
  id: warheads
  effect: changed
- type: system
  id: target-selection
  effect: changed
credit: [ZivDero]
---

A warhead can now deal more or less damage to one kind of object, whatever its armor, with `InfantryModifier=`, `VehicleModifier=`, `AircraftModifier=`, `BuildingModifier=` and `TerrainModifier=`. Each multiplies the `Verses=` value, both for damage and when an object chooses a weapon or a target.

The keys follow Vinifera.
