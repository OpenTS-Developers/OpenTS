---
enum_id: ArmorType
slug: armor
title: Armor
summary: Armor classes used when warheads calculate their effectiveness against a target.
representation: token
bindings:
  key_value_types: [ArmorType]
  scripting_parameter_types: []
source_files: [code/armor.hh, code/armortype.cpp, code/ccini.cpp]
values:
  - { constant: ARMOR_NONE, value: 0, input: "none", meaning: "Unarmored target class." }
  - { constant: ARMOR_WOOD, value: 1, input: "wood", meaning: "Wood and other light structural armor." }
  - { constant: ARMOR_ALUMINUM, value: 2, input: "light", meaning: "Light vehicle armor." }
  - { constant: ARMOR_STEEL, value: 3, input: "heavy", meaning: "Heavy vehicle armor." }
  - { constant: ARMOR_CONCRETE, value: 4, input: "concrete", meaning: "Concrete building armor." }
---

These five classes are always present. [`[ArmorTypes]`](/formats/rules-registries/#armor-types) adds more, numbered from 5 in the order they are registered.

[`Armor=`](/keys/armor/#scope-aircrafttype) and [`BaseArmor=`](/keys/basearmor/) match class names without regard to case. How much damage a warhead deals to each class is set by that warhead's [`Verses`](/keys/verses/) list, which has one entry per class in numerical order. [`ForceFire`](/keys/forcefire/), [`PassiveAcquire`](/keys/passiveacquire/) and [`Retaliate`](/keys/retaliate/#scope-warheadtype) list permissions in the same order.

The `wood` class is also tested outside `Verses`. A [`Wood=yes`](/keys/wood/) warhead can reduce a wall overlay whose class is `wood`, and only a terrain object whose class is `wood` can catch fire. [`Armor`](/keys/armor/#scope-aircrafttype) covers both.

:::caution[Check the spelling of armor names]
A misspelled name in `Armor=` reads as `none`, an ordinary class, so every warhead uses its value for `none` against the type. The debug log names the section and the misspelled value.
:::
