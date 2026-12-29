---
key: SelfHealCap
summary: How far units and buildings can heal themselves, as a share of their full health, unless they have their own limit.
section: repair#global-defaults
see_also: ["SelfHealingCap", "SelfHealStep", "SelfHealRate", "SelfHealing", "ConditionYellow"]
when_omitted:
  kind: value
  value: "-1"
  note: "With a negative number, [`ConditionYellow`](/keys/conditionyellow/) is used."
---

`100%` heals them completely, and `0` turns self-healing off for everything without a [`SelfHealingCap`](/keys/selfhealingcap/). With values in between, the last step can take their health a little above the limit.

Without `SelfHealCap`, a change to [`ConditionYellow`](/keys/conditionyellow/) also changes how far they heal.
