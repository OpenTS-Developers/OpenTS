---
enum_id: SpeedType
slug: speed-type
title: Locomotion speed type
summary: The names of the percentages that each land type has for the speed of units.
representation: token
bindings:
  key_value_types: [SpeedType]
  scripting_parameter_types: []
source_files: [code/speed.hh, code/const.cpp]
values:
  - { constant: SPEED_FOOT, value: 0, input: "Foot", meaning: "All infantry uses it." }
  - { constant: SPEED_TRACK, value: 1, input: "Track", meaning: "Default for vehicles with `Crusher=yes`. On slopes, `TrackedUphill` and `TrackedDownhill` apply instead of the `Wheeled` settings." }
  - { constant: SPEED_WHEEL, value: 2, input: "Wheel", meaning: "Default for all other vehicles. Its percentages also determine which land is open to a [`MovementZone`](/keys/movementzone/)." }
  - { constant: SPEED_HOVER, value: 3, input: "Hover", meaning: "For hover units." }
  - { constant: SPEED_WINGED, value: 4, input: "Winged", meaning: "All aircraft use it, but terrain has no effect on them. Not useful for vehicles." }
  - { constant: SPEED_FLOAT, value: 5, input: "Float", meaning: "For ships. Buildings with [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) also use it." }
  - { constant: SPEED_AMPHIBIOUS, value: 6, input: "Amphibious", meaning: "For vehicles that drive on land and in water." }
  - { constant: SPEED_CREEP, value: 7, input: "Creep", meaning: "Has no special use." }
  - { constant: SPEED_FLOAT_BEACH, value: 8, input: "FloatBeach", meaning: "For ships that can also go onto beaches, with `MovementZone=WaterBeach`." }
---

Every [land type](/reference/enums/land-type/) has a section with one percentage for each speed type. [`SpeedType`](/keys/speedtype/) sets which of them a vehicle uses:

```ini title="rules.ini"
[Beach]
Hover=100%              ; full speed
Track=0%                ; can't enter it
```

A percentage that isn't set is `0%`. Before you use a speed type that the land types don't have yet, such as `FloatBeach`, add it to the sections of all land types that the vehicle should cross.

The speed type doesn't change how a vehicle moves. To make it hover, for example, set its [`Locomotor`](/keys/locomotor/).
