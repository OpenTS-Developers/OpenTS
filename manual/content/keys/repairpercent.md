---
key: RepairPercent
summary: Cost of a full repair of a building, vehicle or aircraft, as a share of its cost.
section: repair#building-repair
when_omitted:
  kind: value
  value: ".25"
---

Every repair step costs the same:

```text
steps    = Strength / RepairStep, rounded down
per step = Cost / steps, rounded down
           × RepairPercent, rounded down, at least 1
```

Because of the rounding, a full repair usually costs a little less than this share. If something is cheap and has a high [`Strength`](/keys/strength/#scope-aircrafttype), it can cost much more, because each step costs at least 1 credit. A higher [`RepairStep`](/keys/repairstep/) helps, because it means fewer steps.

`Cost` is the value from the rules, without the multipliers of the country or the difficulty. If a building comes with a [`FreeUnit`](/keys/freeunit/), the cost of that unit is subtracted first.
