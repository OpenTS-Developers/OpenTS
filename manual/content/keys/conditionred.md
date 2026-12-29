---
key: ConditionRed
summary: The health at which the health bar of units and buildings turns red, as a share of their full health.
section: destruction-and-debris#damage-states
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: ".5"
---

You can also write it as a percentage, such as `25%`. `0` turns red health off. If it isn't lower than [`ConditionYellow`](/keys/conditionyellow/), the health bar never turns yellow.

At red health:

- With the game option [Multi Engineer](/systems/capture/#multi-engineer), engineers can capture an enemy building. If it has more health, they only damage it.
- [Engineers of the AI](/systems/capture/#ai-engineers) repair their own buildings and those of allies.
- The AI can [sell the building](/systems/ai-base-building/#ai-building-repair) if it is short of credits.
- Units and buildings take longer to [cloak](/systems/cloaking/#cloaking).
- [Tiberian Fiends](/systems/capture/#tiberian-fiends) that are hit can run to Tiberium.
- Aircraft in the air leave a trail of smoke.

A hit that takes the health below this value sets off triggers with the event [Quarter health](/mapping/events/tevent-enter-red/).
