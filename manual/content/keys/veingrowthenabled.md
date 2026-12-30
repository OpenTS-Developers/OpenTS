---
key: VeinGrowthEnabled
summary: Sets whether veins grow on this map.
section: veins#growth
see_also: ["MaxVeinholeGrowth", "VeinholeGrowthRate"]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, harvested veins don't grow back either. The veins that are already on the map still damage units and can be harvested, and they normally still disappear when their monster is destroyed.

The trigger action [Vein growth](/mapping/actions/taction-vein-growth/) changes this setting during the game.
