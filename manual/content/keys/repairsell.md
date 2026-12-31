---
key: RepairSell
summary: The minimum IQ at which a house repairs its damaged buildings automatically, and sells badly damaged ones when it is short of money.
section: base-attacked#iq
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "3"
---

The AI doesn't repair all of its buildings. The other conditions for [repairs and sales](/systems/ai-base-building/) also have to be met.

With `0`, this applies to all houses, so the buildings of players are also repaired and sold automatically.
