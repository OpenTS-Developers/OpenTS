---
key: TiberiumSpreadRadius
summary: How many cells around the landing point of a debris or meteor animation can get Tiberium.
section: debris#tiberium
see_also: ["IsTiberium", "TiberiumSpawnType", "system:tiberium"]
when_omitted:
  kind: value
  value: "0"
---

Despite its name, a higher value only selects more of the eight cells next to the one where the animation lands. That cell never gets Tiberium.

With the default of `0`, only one cell can get Tiberium: the one to the north, which is up and to the right on the screen. To turn Tiberium off, set [`IsTiberium=no`](/keys/istiberium/#scope-animtype) instead.
