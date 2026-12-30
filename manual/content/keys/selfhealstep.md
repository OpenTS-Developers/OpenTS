---
key: SelfHealStep
summary: Health restored in each step when units and buildings heal themselves, unless they have their own value.
section: repair#global-defaults
see_also: ["SelfHealingStep", "SelfHealCap", "SelfHealRate", "SelfHealing", "RepairStep", "IRepairStep"]
when_omitted:
  kind: value
  value: "1"
---

Values below `1` work like `1`. [`RepairStep`](/keys/repairstep/) and [`IRepairStep`](/keys/irepairstep/) don't change self-healing.
