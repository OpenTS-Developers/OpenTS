---
key: Icebreaker
summary: Makes a vehicle break all ice that it gets to, regardless of its Weight.
section: terrain#ice
see_also: ["IceBreakingWeight", "IceCrackingWeight", "MovementZone"]
when_omitted:
  kind: value
  value: "no"
---

An icebreaker sinks with the ice unless its [`MovementZone`](/reference/enums/movement-zone/) is `Water`, `WaterBeach` or one of the amphibious ones.

With `MovementZone=Water` or `WaterBeach`, ships don't look for a way through solid ice, because it counts as land. They only break the ice next to their path.
