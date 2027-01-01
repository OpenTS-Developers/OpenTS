---
key: CrateRadius
summary: How far from the crate armor, speed, firepower, cloak and veteran crates work, in cells.
section: crates#armor-speed-and-firepower
when_omitted:
  kind: value
  value: "2.5"
---

With less than `3`, the unit that picks up the crate can miss the effect, because it isn't in the cell of the crate yet. With `0`, these crates have no effect.

The distance is measured to the center of a unit or building, and has to be lower than this value.
