---
enum_id: TargetPropertyType
slug: target-property
title: Target property
summary: Which building a team chooses if there are several of the same type.
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [target-property]
source_files: [code/target.hh, code/team.cpp, code/map.cpp]
values:
  - { constant: TPROPERTY_LEAST_THREAT, value: 0, input: "0", meaning: "The building in the least dangerous area." }
  - { constant: TPROPERTY_GREATEST_THREAT, value: 1, input: "1", meaning: "The building in the most dangerous area." }
  - { constant: TPROPERTY_NEAREST, value: 2, input: "2", meaning: "The nearest building." }
  - { constant: TPROPERTY_FARTHEST, value: 3, input: "3", meaning: "The farthest building." }
---

This is for the script missions [Attack enemy building](/mapping/missions/tmission-attack-building-with-property/) and [Moveto enemy building](/mapping/missions/tmission-moveto-building-with-property/). They store the property and the building in one number:

```text
argument = property × 65536 + number of the BuildingType
```

The number of the BuildingType is its position in `[BuildingTypes]`, counted from `0`. For example, `131073` is property `2` with BuildingType `1`: the nearest building of this type. The labels in front of the entries don't matter. [Add new buildings at the end](/formats/rules-registries/#new-types) of the list, or the scripts choose other ones.

The team first chooses among the buildings of the AI's [enemy](/systems/base-attacked/). If the AI's enemy has no building of this type that the team can get to, the team looks for one belonging to another player, even a neutral one, but not an ally. With [`OnlyTargetHouseEnemy=yes`](/keys/onlytargethouseenemy/), it doesn't do this.

For the properties `0` and `1`, how dangerous an area is depends on the [`ThreatPosed`](/keys/threatposed/) of everything in and around it, even the building itself. The strength and the cost of the building don't matter.
