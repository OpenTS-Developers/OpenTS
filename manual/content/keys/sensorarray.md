---
key: SensorArray
summary: Whether the structure marks the cells around it as sensed, revealing cloaked objects standing there.
see_also: [SensorsSight, CloakRadiusInCells, ImmuneToEMP, "system:power", "system:cloaking"]
when_omitted:
  kind: value
  value: "no"
---

A sensor array reveals cloaked objects to its owner. Its detection radius is [`SensorsSight`](/keys/sensorssight/) when positive and [`CloakRadiusInCells`](/keys/cloakradiusincells/) otherwise. [Sensor coverage](/systems/cloaking/#sensor-coverage) explains which cells it senses and how coverage overlaps.

The array senses only while it is [operational](/systems/power/#defenses), from the moment its construction finishes and it first opens. Switching it off, stunning it with an [EM pulse](/systems/emp-pulse/) or a power shortfall that takes it out of service ends its coverage, and coverage returns when the array is operational again. A shortfall affects only an array whose type is `Powered=yes`, draws power and is `TogglePower=yes`.

The array stops sensing for its old owner when destroyed, removed from the map or captured. A captured array senses for its new owner while operational.

To keep an array sensing during an EM pulse, set [`ImmuneToEMP=yes`](/keys/immunetoemp/) in its section.
