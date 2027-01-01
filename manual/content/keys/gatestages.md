---
key: GateStages
summary: Number of frames that a gate has for opening.
section: walls-and-gates#gate-artwork
when_omitted:
  kind: value
  value: "9"
---

With `1`, the gate looks the same whether it is open or closed.

From frame `GateStages` / 2 (rounded down) on, the gate no longer hides the units behind it. Draw it so that it is nearly down by then.

If the value isn't lower than [`BuildupTime`](/keys/builduptime/) × 900, the gate has no buildup animation.
