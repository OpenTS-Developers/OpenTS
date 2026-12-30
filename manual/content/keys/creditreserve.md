---
key: CreditReserve
summary: Credits that the AI needs before it starts to repair a building.
section: ai-base-building#ai-building-repair
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "1000"
---

With a higher value, the AI repairs less and can sell more damaged buildings. With `0`, it starts repairs with any amount of credits and never sells a building instead.

Stored Tiberium counts too. A repair that has started goes on below this amount, until the AI can't pay for the next step.
