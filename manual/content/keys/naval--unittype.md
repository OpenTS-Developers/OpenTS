---
key: Naval
scope: unittype
label: Vehicles
summary: The vehicle is built at a naval yard instead of a war factory.
section: locomotors#naval-units
see_also: ["ProductionCategory"]
when_omitted:
  kind: value
  value: "no"
---

This alone doesn't put the vehicle on water: that depends on its [`SpeedType`](/keys/speedtype/) and [`MovementZone`](/keys/movementzone/).

If the vehicle also has a [`ProductionCategory`](/keys/productioncategory/), that determines where it is built.
