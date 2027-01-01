---
key: PowerTurbine
scope: side
label: Sides
summary: The power plant upgrade that the AI of this side builds when it needs more power.
section: ai-base-building#power-plants
see_also: [RegularPowerPlant, AIUseTurbineUpgradeProbability]
when_omitted:
  kind: computed
  note: The first side uses [`GDIPowerTurbine`](/keys/gdipowerturbine/). Other sides have none.
---

It has to fit on the [`RegularPowerPlant`](/keys/regularpowerplant/) of the side: set this power plant as its [`PowersUpBuilding`](/keys/powersupbuilding/). A side without a `RegularPowerPlant` never uses it.

If the power plant has room for several upgrades, use [`PowersUpToLevel=-1`](/keys/powersuptolevel/), the default. With any other value, the AI can't place a second one on it.

If the same file also sets `GDIPowerTurbine` for the first side, `PowerTurbine` is used. In a later file, such as a map, the older setting replaces it.
