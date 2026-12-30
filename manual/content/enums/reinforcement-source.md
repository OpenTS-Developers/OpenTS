---
enum_id: SourceType
slug: reinforcement-source
title: Reinforcement source
summary: Edges of the map where the reinforcements of a house arrive.
representation: token
bindings:
  key_value_types: [sourcetype]
  scripting_parameter_types: []
source_files: [code/source.hh, code/_source.cpp, code/display.cpp, code/reinf.cpp]
values:
  - { constant: SOURCE_NORTH, value: 0, input: "North", meaning: "Upper edge of the map." }
  - { constant: SOURCE_EAST, value: 1, input: "East", meaning: "Right edge of the map." }
  - { constant: SOURCE_SOUTH, value: 2, input: "South", meaning: "Lower edge of the map." }
  - { constant: SOURCE_WEST, value: 3, input: "West", meaning: "Left edge of the map." }
  - { constant: SOURCE_AIR, value: 4, input: "Air", meaning: "Don't use it. Reinforcements arrive at the upper edge, as with `North`." }
---

This is the value of [`Edge`](/keys/edge/) for the houses in a mission. Teams with a `Waypoint` arrive at the edge that is nearest to it instead.
