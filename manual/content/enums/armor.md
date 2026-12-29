---
enum_id: ArmorType
slug: armor
title: Armor
summary: The five original armor types and their order in the settings of warheads.
representation: token
bindings:
  key_value_types: [ArmorType]
  scripting_parameter_types: []
source_files: [code/armor.hh, code/armortype.cpp, code/ccini.cpp]
values:
  - { constant: ARMOR_NONE, value: 0, input: "none", meaning: "Default for units and buildings. First value in lists such as `Verses`." }
  - { constant: ARMOR_WOOD, value: 1, input: "wood", meaning: "Default for terrain objects, such as trees, which can only catch fire with it. Walls with it can also be damaged by warheads with [`Wood=yes`](/keys/wood/). Second value in the lists." }
  - { constant: ARMOR_ALUMINUM, value: 2, input: "light", meaning: "Third value in the lists." }
  - { constant: ARMOR_STEEL, value: 3, input: "heavy", meaning: "Fourth value in the lists." }
  - { constant: ARMOR_CONCRETE, value: 4, input: "concrete", meaning: "Fifth value in the lists." }
---

[`Armor`](/keys/armor/#scope-aircrafttype) sets the armor type of a unit or building. The lists in warheads, such as [`Verses`](/keys/verses/) and [`ForceFire`](/keys/forcefire/#scope-warheadtype), have one value for each armor type in this order.

You can [add armor types](/formats/rules-registries/#armor-types). They come after the original ones in these lists.
