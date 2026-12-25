---
title: Add custom armor classes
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

The new `[ArmorTypes]` section in `RULES.INI` or a map adds armor classes that object types can name with `Armor=`. A class's own section can set `BaseArmor=` to copy the damage values of another class, or `Modifier=` to set the damage it takes from warheads that do not mention it. A warhead's `Verses=` list continues with the added classes, and `Modifier.<armor>=` sets one class by name.

`Organic=` on a warhead now decides whether infantry using it is limited to infantry targets when it looks for one. Without the key, a warhead that deals `0%` to `heavy` armor still limits it.

The feature and its keys follow Vinifera.
