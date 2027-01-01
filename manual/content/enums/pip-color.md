---
enum_id: PipEnum
slug: pip-color
title: Pip color
summary: "The colors of the pips that show infantry inside a transport."
representation: token
bindings:
  key_value_types: [pipenum]
  scripting_parameter_types: []
source_files: [code/pip.hh, code/ccini.cpp]
values:
  - { constant: PIP_EMPTY, value: 0, input: "empty", meaning: "An empty pip. Infantry with this pip looks like an empty passenger slot." }
  - { constant: PIP_GREEN, value: 1, input: "green", meaning: "Default for infantry. Vehicles inside a transport are always green, and so is the first type of Tiberium in a harvester." }
  - { constant: PIP_YELLOW, value: 2, input: "yellow", meaning: "Also used for the health bar of a building at yellow health." }
  - { constant: PIP_WHITE, value: 3, input: "white", meaning: "Only used for infantry." }
  - { constant: PIP_RED, value: 4, input: "red", meaning: "Also used for the health bar of a building at red health." }
  - { constant: PIP_BLUE, value: 5, input: "blue", meaning: "Also used for all other types of Tiberium in a harvester." }
---

Set one of these colors as the [`Pip`](/keys/pip/) of an infantry type.

You can change the colors by editing the [pictures of the pips](/systems/band-selection/#pictures). The number of each color is its frame, in `PIPS2.SHP` for units and in `PIPS.SHP` for buildings.
