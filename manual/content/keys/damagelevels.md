---
key: DamageLevels
summary: The number of damage levels of a wall. Each hit can take one.
section: walls-and-gates#wall-damage
see_also: ["Strength"]
when_omitted:
  kind: value
  value: "1"
---

Each level needs its own [frames](/systems/walls-and-gates/#wall-artwork) in the SHP file. Don't set more than `15`, or connected sections can't be destroyed.

With `3` or more, when a hit leaves a section with only one level, the undamaged sections of the same wall to its north, east, south and west are hit with 200 damage. If their [`Strength`](/keys/strength/#scope-overlaytype) is 200 or less, they always lose a level.
