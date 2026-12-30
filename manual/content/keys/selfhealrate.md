---
key: SelfHealRate
summary: Time between two steps when units and buildings heal themselves, in minutes at 15 fps, unless they have their own rate.
section: repair#global-defaults
see_also: ["SelfHealingRate", "SelfHealStep", "SelfHealCap", "SelfHealing", "RepairRate"]
when_omitted:
  kind: value
  value: "-1"
  note: "With a negative number, [`RepairRate`](/keys/repairrate/) is used."
---

With `0`, they heal a step in every frame.

Without `SelfHealRate`, a change to [`RepairRate`](/keys/repairrate/) also changes how fast units and buildings heal themselves.
