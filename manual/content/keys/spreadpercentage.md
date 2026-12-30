---
key: SpreadPercentage
summary: Largest share of the cells of a Tiberium type that can spread at the same time.
section: tiberium#growing-and-spreading
see_also: [Spread]
when_omitted:
  kind: value
  value: "0.1"
---

A round never has more than 25 of these cells, so on large fields, lower [`Spread`](/keys/spread/#scope-tiberium) to make the type spread faster.

With `0`, the type doesn't spread, but [Tiberium trees](/systems/tiberium/#tiberium-trees) can still plant it.
