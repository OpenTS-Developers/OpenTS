---
key: SelfHealingRate
summary: Time between two steps when a unit or building heals itself, in minutes at 15 fps.
section: repair#self-healing
see_also: ["SelfHealRate", "SelfHealingStep", "SelfHealingCap", "SelfHealing"]
when_omitted:
  kind: value
  value: "-1"
  note: "With a negative number, [`SelfHealRate`](/keys/selfhealrate/) is used."
---

With `0`, it heals a step in every frame.
