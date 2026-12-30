---
key: SelfHealing
summary: Lets a unit or building heal itself.
section: repair#self-healing
see_also: ["SelfHealStep", "SelfHealRate", "SelfHealCap", "SelfHealingStep", "SelfHealingRate", "SelfHealingCap"]
when_omitted:
  kind: value
  value: "no"
---

With `no`, units and buildings with the ability `SELF_HEAL` still heal themselves. To prevent that, set [`SelfHealingCap=0`](/keys/selfhealingcap/).

After a building has healed itself, it can still show its damaged animations until it takes damage or is repaired.
