---
enum_id: BSizeType
slug: building-foundation
title: Building foundation
summary: The sizes that a building or terrain object can have on the map.
representation: token
bindings:
  key_value_types: [BSizeType]
  scripting_parameter_types: []
source_files: [code/bsize.hh, code/ccini.cpp]
values:
  - { constant: BSIZE_11, value: 0, input: "1x1", meaning: "1 cell." }
  - { constant: BSIZE_21, value: 1, input: "2x1", meaning: "2 cells down to the right, 1 cell down to the left." }
  - { constant: BSIZE_12, value: 2, input: "1x2", meaning: "1 cell down to the right, 2 cells down to the left." }
  - { constant: BSIZE_22, value: 3, input: "2x2", meaning: "2 cells down to the right, 2 cells down to the left." }
  - { constant: BSIZE_23, value: 4, input: "2x3", meaning: "2 cells down to the right, 3 cells down to the left." }
  - { constant: BSIZE_32, value: 5, input: "3x2", meaning: "3 cells down to the right, 2 cells down to the left." }
  - { constant: BSIZE_33, value: 6, input: "3x3", meaning: "3 cells down to the right, 3 cells down to the left." }
  - { constant: BSIZE_35, value: 7, input: "3x5", meaning: "3 cells down to the right, 5 cells down to the left." }
  - { constant: BSIZE_42, value: 8, input: "4x2", meaning: "4 cells down to the right, 2 cells down to the left." }
  - { constant: BSIZE_33_REF, value: 9, input: "3x3Refinery", meaning: "Like `3x3`, without the middle cell of the side at the lower right." }
  - { constant: BSIZE_13, value: 10, input: "1x3", meaning: "1 cell down to the right, 3 cells down to the left." }
  - { constant: BSIZE_31, value: 11, input: "3x1", meaning: "3 cells down to the right, 1 cell down to the left." }
  - { constant: BSIZE_43, value: 12, input: "4x3", meaning: "4 cells down to the right, 3 cells down to the left." }
  - { constant: BSIZE_14, value: 13, input: "1x4", meaning: "1 cell down to the right, 4 cells down to the left." }
  - { constant: BSIZE_15, value: 14, input: "1x5", meaning: "1 cell down to the right, 5 cells down to the left." }
  - { constant: BSIZE_26, value: 15, input: "2x6", meaning: "2 cells down to the right, 6 cells down to the left." }
  - { constant: BSIZE_25, value: 16, input: "2x5", meaning: "2 cells down to the right, 5 cells down to the left." }
  - { constant: BSIZE_53, value: 17, input: "5x3", meaning: "5 cells down to the right, 3 cells down to the left." }
  - { constant: BSIZE_44, value: 18, input: "4x4", meaning: "4 cells down to the right, 4 cells down to the left." }
  - { constant: BSIZE_34, value: 19, input: "3x4", meaning: "3 cells down to the right, 4 cells down to the left." }
  - { constant: BSIZE_64, value: 20, input: "6x4", meaning: "6 cells down to the right, 3 cells down to the left, and 3 more cells along the side at the lower left." }
  - { constant: BSIZE_00, value: 21, input: "0x0", meaning: "No cells." }
---

The directions are those on the screen, starting from the top cell. Set one of these names as [`Foundation`](/keys/foundation/#scope-buildingtype) in `art.ini`. Other sizes, such as `5x5`, aren't possible: the building normally gets `1x1` then.

The three extra cells of `6x4` are the second to fourth cells from the left.

Units can go through a building with `0x0`, and players can't build next to it.

For [terrain objects](/keys/foundation/#scope-terraintype), only use the first eight sizes, or the game can freeze. With `3x5`, a terrain object has 4 cells down to the right and 2 cells down to the left.
