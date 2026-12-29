---
key: MovementRestrictedTo
summary: "The only land type that the vehicle can drive on, such as rails."
section: movement-and-terrain#trains
see_also: ["IsTrain", "Passive", "SpeedType"]
when_omitted:
  kind: value
  value: none
---

All other [land types](/reference/enums/land-type/) become impassable for the vehicle, except in tunnels and on rail bridges. It also works on vehicles that aren't trains.

The vehicle's [`SpeedType`](/keys/speedtype/) and [`MovementZone`](/keys/movementzone/) have to allow the land type too, or the vehicle can't move.

If a player clicks next to the rails, the vehicle drives to the rail cell beside that place. If there is none, it normally drops the order.
