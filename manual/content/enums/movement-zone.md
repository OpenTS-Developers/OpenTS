---
enum_id: MZoneType
slug: movement-zone
title: Movement zone
summary: The terrain and obstacles through which units can find a way.
representation: token
bindings:
  key_value_types: [mzonetype]
  scripting_parameter_types: []
source_files: [code/mzone.hh, code/ccini.cpp, code/map.cpp, code/cell.cpp]
values:
  - { constant: MZONE_NORMAL, value: 0, input: "Normal", meaning: "Land." }
  - { constant: MZONE_CRUSHER, value: 1, input: "Crusher", meaning: "Land and crushable overlays, such as sandbags." }
  - { constant: MZONE_DESTROYER, value: 2, input: "Destroyer", meaning: "Land, crushable overlays, walls, and trees and rocks that fill their whole cell." }
  - { constant: MZONE_AMPHIBIOUS_DESTROYER, value: 3, input: "AmphibiousDestroyer", meaning: "The same as `Destroyer`, plus water and beaches." }
  - { constant: MZONE_AMPHIBIOUS_CRUSHER, value: 4, input: "AmphibiousCrusher", meaning: "The same as `Crusher`, plus water and beaches." }
  - { constant: MZONE_AMPHIBIOUS, value: 5, input: "Amphibious", meaning: "Land, water and beaches." }
  - { constant: MZONE_SUBTERANNEAN, value: 6, input: "Subterannean", meaning: "Everything except water, beaches and cells that a tree or rock partly fills. Also needed to dig.", note: "Has to be spelled like this." }
  - { constant: MZONE_INFANTRY, value: 7, input: "Infantry", meaning: "Land, and cells that a tree or rock partly fills." }
  - { constant: MZONE_INFANTRY_DESTROYER, value: 8, input: "InfantryDestroyer", meaning: "The same as `Infantry`, plus crushable overlays, walls, and trees and rocks that fill their whole cell." }
  - { constant: MZONE_FLYER, value: 9, input: "Fly", meaning: "Everything." }
  - { constant: MZONE_WATER, value: 10, input: "Water", meaning: "Water." }
  - { constant: MZONE_WATER_BEACH, value: 11, input: "WaterBeach", meaning: "Water and beaches." }
---

[`MovementZone`](/keys/movementzone/) sets one of these values for a unit. It determines where the unit can find a way. To enter the terrain, a vehicle also needs a [`SpeedType`](/reference/enums/speed-type/) with more than `0%` for it.

"Land" is terrain where the `Wheel` percentage of the [land type](/systems/terrain/) is above `1%`. Water and beaches never count as land. Overlays, trees and rocks can close it, as the table says.

No value includes cells outside the playable area. An active [firestorm wall](/systems/laser-fences/) is closed to all values except `Subterannean` and `Fly`.
