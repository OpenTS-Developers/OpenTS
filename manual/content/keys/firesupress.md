---
key: FireSupress
summary: Size of the area around a target in which weapons with Supress look for buildings of their owner and allies, in cells.
section: target-selection#friendly-fire
when_omitted:
  kind: value
  value: "1"
  note: "With this value, [`Supress`](/keys/supress/) has no effect."
---

`2` checks the 8 cells around the target, and `3` the 24 cells around it. Fractions are rounded down, and values below `2` check none.

A building counts once for each of its cells in this area, so large buildings have a stronger effect.
