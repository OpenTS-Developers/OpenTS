---
key: RegularPowerPlant
scope: side
label: Sides
summary: The power plant that the AI of this side builds when it needs more power.
section: ai-base-building#power-plants
see_also: [AdvancedPowerPlant, PowerTurbine, BuildPower]
when_omitted:
  kind: computed
  note: The first side uses [`GDIPowerPlant`](/keys/gdipowerplant/), and the second [`NodRegularPower`](/keys/nodregularpower/). For other sides, the AI uses [`BuildPower`](/keys/buildpower/).
---

The AI doesn't check the `Owner` or `TechLevel` of this power plant, so it can also be one that the players of this side can't build.

If the same file also sets [`GDIPowerPlant`](/keys/gdipowerplant/) or [`NodRegularPower`](/keys/nodregularpower/) for this side, the setting of the side is used. In a later file, such as a map, the older setting replaces it.
