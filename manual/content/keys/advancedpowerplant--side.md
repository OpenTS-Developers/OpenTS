---
key: AdvancedPowerPlant
scope: side
label: Sides
summary: The advanced power plant that the AI of this side builds when it needs more power.
section: ai-base-building#power-plants
see_also: [RegularPowerPlant, PowerTurbine]
when_omitted:
  kind: computed
  note: The second side uses [`NodAdvancedPower`](/keys/nodadvancedpower/). Other sides have none.
---

The AI checks its `Prerequisite`, but not its `Owner` or `TechLevel`. If the `Prerequisite` contains a group such as `RADAR`, the AI uses [its own list](/systems/ai-base-building/#building-lists) for it.

If the same file also sets `NodAdvancedPower` for the second side, `AdvancedPowerPlant` is used. In a later file, such as a map, the older setting replaces it.
