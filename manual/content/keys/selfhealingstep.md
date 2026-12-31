---
key: SelfHealingStep
summary: Health restored in each step when a unit or building heals itself.
section: repair#self-healing
see_also: ["SelfHealStep", "SelfHealingCap", "SelfHealingRate", "SelfHealing"]
when_omitted:
  kind: value
  value: "-1"
  note: "With a negative number, [`SelfHealStep`](/keys/selfhealstep/) is used."
---

`0` restores 1 point of health per step, like `1`.
