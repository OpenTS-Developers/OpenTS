---
key: VeteranRatio
summary: How much a unit or building has to destroy to gain a rank, as a multiple of its own cost.
section: veterancy#promotion
when_omitted:
  kind: value
  value: "10"
---

It applies to all types. The only way to change the speed of promotion for a single one is its [`Cost`](/keys/cost/#scope-aircrafttype).

At `0`, one kill is enough for the highest rank that `VeteranCap` allows. The same happens to a unit without a `Cost`. So set one for units that can't be built too, and for their enemies: if a unit without a `Cost` destroys another one without a `Cost`, it can lose the ability to gain experience for good.
