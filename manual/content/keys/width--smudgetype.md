---
key: Width
scope: smudgetype
label: Smudges
summary: Number of cells that the smudge covers from its top cell down to the right.
section: terrain#smudges
see_also: ["Height", "Crater", "Burn"]
when_omitted:
  kind: value
  value: "1"
---

With `0`, the smudge can still be chosen, but it is invisible.

At the top cell of a destroyed building with at least 2x2 cells, the game prefers smudges with both `Width` and [`Height`](/keys/height/#scope-smudgetype) above `1`.
