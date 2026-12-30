---
key: ConditionYellow
summary: The health at which the health bar of units and buildings turns yellow, as a share of their full health.
section: destruction-and-debris#damage-states
when_omitted:
  kind: value
  value: ".5"
---

You can also write it as a percentage, such as `50%`. `0` turns yellow health off.

At yellow health:

- Buildings show their [damaged artwork](/systems/building-animations/).
- Vehicles with the [drive locomotor](/systems/locomotors/#choosing-a-locomotor) move at 75% of their speed.
- Smoke and sparks can come out of units and buildings.
- [Low power](/systems/power/#damage) no longer damages buildings.
- Aircraft of the AI can fly to a [service depot](/systems/aircraft-operations/#aircraft-of-the-ai).

[Self-healing](/systems/repair/#self-healing) ends as soon as the health is above this value, unless [`SelfHealCap`](/keys/selfhealcap/) or [`SelfHealingCap`](/keys/selfhealingcap/) sets another limit.

With a value other than `50%`, some effects no longer start together with the yellow health bar. [`BlowupSound`](/keys/blowupsound/), the fires on buildings and [smoke](/systems/destruction-and-debris/#smoke-and-sparks) need a hit that takes the health below half, or below [`ConditionRed`](/keys/conditionred/).
