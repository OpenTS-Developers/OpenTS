---
key: PoseDir
summary: Direction that aircraft face when they land away from a building.
section: aircraft-operations#landing-without-a-pad
see_also: [PadAircraft, HoverPad, SeparateAircraft]
when_omitted:
  kind: value
  value: "0"
---

Always use `0`, which is north. The game uses the value in two ways: from 0 to 7 for aircraft that land, and from 0 to 255 for new ones that appear on their factory or landing pad. With `2`, landing aircraft face east and new ones almost north.

Aircraft with passengers or a vehicle on board land in the direction in which they are flying. On a landing pad, aircraft face in the direction of the building.
