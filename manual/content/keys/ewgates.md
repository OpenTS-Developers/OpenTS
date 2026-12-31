---
key: EWGates
summary: List of the gates that the AI can build in the north and south sides of the wall around its base.
section: ai-base-building#walls
see_also: [NSGates]
when_omitted:
  kind: value
  value: ""
---

:::danger
If the AI plans a gate for the north or south side and no entry has its country in [`Owner`](/keys/owner/), the game crashes. For a country without gates, set [`AIBuildsWalls=no`](/keys/aibuildswalls/#scope-side) for its side and don't use `-3` in [base plans in maps](/systems/ai-base-building/#base-plans-in-maps).
:::

The AI always leaves 3 cells for the gate. A shorter gate leaves a gap in the wall, and a longer one doesn't fit. The building also needs [`Gate=yes`](/keys/gate/).
