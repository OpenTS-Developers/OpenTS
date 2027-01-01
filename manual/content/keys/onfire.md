---
key: OnFire
summary: Three fires, one of which can appear on each cell of a building when a warhead with Sparky=yes damages it.
section: destruction-and-debris#burning-buildings
see_also: [CellAnim, Sparky, SmallFire, LargeFire, TreeFire]
when_omitted:
  kind: value
  value: ""
---

Set three animations. If there are fewer, the game starts again with the first one. More than three have no effect.

The first one is the most common, and the third is rare. So put the smallest fire first and the largest last.

A warhead with [`CellAnimChance`](/keys/cellanimchance/) picks any animation of the list, all equally often.
