---
key: TreeStrength
summary: Strength of all trees and other terrain objects that have none of their own.
section: terrain#terrain-objects
see_also: [Strength, VeinholeTypeClass]
when_omitted:
  kind: value
  value: "25"
---

Set it above `0`, or these terrain objects look almost destroyed and can't be damaged. To protect one from damage, use [`Immune=yes`](/keys/immune/#scope-aircrafttype).

A map can't change this value for terrain objects that already got it from `rules.ini`. In the map, set their [`Strength`](/keys/strength/#scope-aircrafttype) instead.
