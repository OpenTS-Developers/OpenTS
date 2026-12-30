---
key: ConcreteWalls
summary: List of the walls that the AI can build around its base.
section: ai-base-building#walls
when_omitted:
  kind: value
  value: ""
---

:::danger
If the AI plans a wall and no entry has its country in [`Owner`](/keys/owner/), the game crashes. For a country without walls, set [`AIBuildsWalls=no`](/keys/aibuildswalls/#scope-side) for its side and don't use `-3` in [base plans in maps](/systems/ai-base-building/#base-plans-in-maps).
:::

Each entry needs the usual settings of a [wall](/systems/walls-and-gates/#walls), including `Wall=yes` and a [`ToOverlay`](/keys/tooverlay/).
