---
title: Allow mods to add their own armor types
category: feature
release: 0.3.0
targets:
- type: format
  id: rules-registries
  effect: changed
- type: enum
  id: ArmorType
  effect: changed
- type: enum
  id: RTTIType
  effect: changed
- type: key
  id: BaseArmor
  effect: added
- type: key
  id: Modifier
  effect: added
- type: key
  id: Organic
  effect: added
- type: key
  id: Verses
  effect: changed
credit: [ZivDero]
---

You can add armor types in the new section [`[ArmorTypes]`](/formats/rules-registries/#armor-types) of `rules.ini` or a map, and use them in the `Armor` of units and buildings. In the section of the armor type, [`BaseArmor`](/keys/basearmor/) uses the damage percentages of another armor type, and [`Modifier`](/keys/modifier/) sets the percentage for all warheads that have none for it, if it has no `BaseArmor`. In a warhead, the new armor types follow the five original ones in [`Verses`](/keys/verses/), and a line such as `Modifier.plate=50%` sets the value for a single one.

With [`Organic`](/keys/organic/), the warhead of a primary weapon can now set whether infantry only looks for other infantry to attack. Without this setting, that still depends on whether the warhead does `0%` to `heavy`.

These settings come from Vinifera.
