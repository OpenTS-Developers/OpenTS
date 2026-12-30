---
key: AIAlternateProductionCreditCutoff
summary: Below this many credits, the AI takes turns between buildings and units.
section: ai-base-building#production
see_also: ["system:production"]
when_omitted:
  kind: value
  value: "1000"
---

After a building, the AI builds units, and after one or more units, a building again. If it can't build anything of one group, it builds the other. What it has already started is normally finished.

Stored Tiberium counts too. With `0`, the AI never takes turns, and in missions it never does so anyway.
