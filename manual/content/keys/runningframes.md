---
key: RunningFrames
summary: Number of frames for each direction in which burning infantry runs.
section: destruction-and-debris#burning-infantry
see_also: ["IsFlamingGuy", "Start", "Rate"]
when_omitted:
  kind: value
  value: "0"
---

:::danger
Set it to `1` or more on every animation with [`IsFlamingGuy=yes`](/keys/isflamingguy/), or the game crashes.
:::

The SHP needs these frames, in this order:

1. The running frames for each of the 8 directions. The first direction is up on the screen, and the others follow counterclockwise.
2. One frame that is never shown.
3. The death animation.
4. The shadows of all these frames, in the same order.
