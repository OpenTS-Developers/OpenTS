---
key: SellBack
summary: The tech level from which the AI sells badly damaged buildings when it is short of money.
section: base-attacked#iq
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "2"
---

This is compared with the [`TechLevel`](/keys/techlevel/#scope-house-per-scenario) of the house and not with its [`IQ`](/keys/iq/), but the `IQ` has to be at least [`RepairSell`](/keys/repairsell/).

The higher the tech level of the house, the less time damaged buildings normally have before they are sold. With `TechLevel=0`, the AI doesn't sell any this way. There are [other conditions](/systems/ai-base-building/) too.
