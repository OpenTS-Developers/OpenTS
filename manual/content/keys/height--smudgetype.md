---
key: Height
scope: smudgetype
label: Smudges
summary: Number of cells that the smudge covers from its top cell down to the left.
section: terrain#smudges
see_also: ["Width", "Crater", "Burn"]
when_omitted:
  kind: value
  value: "1"
---

With `0`, the smudge can still be chosen, but it is invisible.

At the top cell of a destroyed building with at least 2x2 cells, the game prefers smudges with both [`Width`](/keys/width/#scope-smudgetype) and `Height` above `1`.
