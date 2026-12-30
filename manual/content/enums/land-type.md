---
enum_id: LandType
slug: land-type
title: Land type
summary: The twelve types of ground, which determine who can move and build there.
representation: token
bindings:
  key_value_types: [landtype]
  scripting_parameter_types: []
source_files: [code/land.hh, code/const.cpp, code/cell.cpp, code/isotype.cpp]
values:
  - { constant: LAND_CLEAR, value: 0, input: "Clear", meaning: "Normal ground. The default for overlays." }
  - { constant: LAND_ROAD, value: 1, input: "Road", meaning: "Roads. Vehicles on bridges use its percentages." }
  - { constant: LAND_WATER, value: 2, input: "Water", meaning: "Water, and the edges of ice in theaters where [ice can break](/systems/terrain/#ice)." }
  - { constant: LAND_ROCK, value: 3, input: "Rock", meaning: "Meant for impassable ground. [`CliffBackImpassability`](/keys/cliffbackimpassability/) can turn other ground into it." }
  - { constant: LAND_WALL, value: 4, input: "Wall", meaning: "Only from overlays. It doesn't make them walls: that is [`Wall=yes`](/keys/wall/#scope-overlaytype)." }
  - { constant: LAND_TIBERIUM, value: 5, input: "Tiberium", meaning: "Only from overlays. Harvesters only collect here." }
  - { constant: LAND_BEACH, value: 6, input: "Beach", meaning: "Beaches." }
  - { constant: LAND_ROUGH, value: 7, input: "Rough", meaning: "Rough ground." }
  - { constant: LAND_ICE, value: 8, input: "Ice", meaning: "Ice, which can [crack and break](/systems/terrain/#ice)." }
  - { constant: LAND_RAILROAD, value: 9, input: "Railroad", meaning: "Rails, for [trains](/systems/movement-and-terrain/#trains)." }
  - { constant: LAND_TUNNEL, value: 10, input: "Tunnel", meaning: "The entrances of tunnels." }
  - { constant: LAND_WEEDS, value: 11, input: "Weeds", meaning: "Only from overlays, such as veins. Vein harvesters only collect here." }
---

The land type of a cell normally comes from its tile. An overlay can replace it with its [`Land`](/keys/land/).

Each land type has a section with its name in `rules.ini`, such as `[Clear]`. [Terrain](/systems/terrain/#land-types) explains the settings there. A mod can change them, but can't add a land type.
