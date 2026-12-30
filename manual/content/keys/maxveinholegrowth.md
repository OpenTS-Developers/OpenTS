---
key: MaxVeinholeGrowth
summary: About how many cells of veins each veinhole monster can grow.
section: veins#growth
see_also: ["VeinholeGrowthRate", "VeinGrowthEnabled"]
when_omitted:
  kind: value
  value: "1000"
---

Veins that grow back after harvesting count again. So with vein harvesting, a monster stops growing for the rest of the game at some point, even if its field is small. A higher value allows larger fields and more harvests.

Below `100`, no veins grow. A monster also doesn't grow while its field is too large: it only grows with at most `MaxVeinholeGrowth` - 100 fully grown cells, including those that you have placed on the map.

:::caution
Don't place more than `MaxVeinholeGrowth` cells of veins around a monster. Otherwise some of them can stay on the map when the monster is destroyed.
:::
