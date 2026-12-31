---
title: Allow warheads to do more or less damage to all infantry, vehicles, aircraft, buildings or trees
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

[`InfantryModifier`](/keys/infantrymodifier/), [`VehicleModifier`](/keys/vehiclemodifier/), [`AircraftModifier`](/keys/aircraftmodifier/), [`BuildingModifier`](/keys/buildingmodifier/) and [`TerrainModifier`](/keys/terrainmodifier/) set a damage percentage for a [type of target](/systems/warheads/#damage-by-type-of-target), regardless of its armor type. It is multiplied by the one in `Verses`, for the damage and also when units and buildings choose a weapon or a target.

These settings come from Vinifera.
