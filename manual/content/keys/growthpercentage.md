---
key: GrowthPercentage
summary: Largest share of the cells of a Tiberium type that can grow at the same time.
section: tiberium#growing-and-spreading
see_also: [Growth]
when_omitted:
  kind: value
  value: "0.1"
---

A round never has more than 50 of these cells, so on large fields, lower [`Growth`](/keys/growth/) to make the type grow faster.

With `0`, the type doesn't grow, and it hardly spreads either, because a new cell normally has to grow before it can spread.
