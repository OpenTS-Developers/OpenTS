---
key: SelfHealingCap
summary: How far a unit or building can heal itself, as a share of its full health.
section: repair#self-healing
see_also: ["SelfHealCap", "SelfHealingStep", "SelfHealingRate", "SelfHealing", "ConditionYellow"]
when_omitted:
  kind: value
  value: "-1"
  note: "With a negative number, [`SelfHealCap`](/keys/selfhealcap/) is used."
---

`100%` heals it completely, and `0` turns self-healing off, even with the ability `SELF_HEAL`. With values in between, the last step can take its health a little above the limit.
