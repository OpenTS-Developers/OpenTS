---
key: BuildPower
summary: List of power plants. The AI builds one of them right after its Construction Yard.
section: ai-base-building#building-lists
when_omitted:
  kind: value
  value: ""
---

This first power plant doesn't need [`AIBuildThis=yes`](/keys/aibuildthis/), and its [`TechLevel`](/keys/techlevel/) is ignored. With `AIBuildThis=yes` and a low enough `TechLevel`, the AI normally plans a second one.

When the AI needs more power later, it uses [`RegularPowerPlant`](/keys/regularpowerplant/) and the other settings of its side. It only uses `BuildPower` again for a side without a `RegularPowerPlant`.
