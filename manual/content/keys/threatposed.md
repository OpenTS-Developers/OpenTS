---
key: ThreatPosed
summary: How dangerous this unit or building is for the AI.
section: base-attacked#defending-the-base
see_also: ["system:target-selection"]
when_omitted:
  kind: value
  value: "0"
---

Use `0` or a positive number. The value doesn't change which targets single units choose. For that, set the [target preferences](/systems/target-selection/#target-preferences).

It is also used for the danger in an area of the map:

- The AI's multi-missile and chemical missile are [aimed](/systems/superweapons/#ai-superweapons) at the enemy's building in the most dangerous area.
- Units with [`ThreatAvoidanceCoefficient`](/keys/threatavoidancecoefficient/) and teams with [`AvoidThreats=yes`](/keys/avoidthreats/) make detours around dangerous areas.
- [Teams](/systems/ai-team-production/) prefer a safe place to gather after losses, and their scripts can choose the building with the [least or greatest threat](/reference/enums/target-property/).
