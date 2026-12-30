---
key: VeinholeTypeClass
summary: The TerrainType of all veinhole monsters, which sets their strength and armor.
section: veins#veinhole-monsters
see_also: ["IsVeinhole", "VeinholeMonsters"]
when_omitted:
  kind: value
  value: none
---

:::danger
Don't remove this setting or the section that it names. Without the setting, the game crashes when it loads a map with a veinhole monster or creates a random map with one.
:::

You can't give a single monster on the map a different strength. If the TerrainType has [`Immune=yes`](/keys/immune/#scope-aircrafttype), weapons can't damage the monsters.

The [`Image`](/keys/image/) of the TerrainType has no effect. The artwork is always `VEINHOLE` with the [extension of the theater](/systems/theaters/#files), such as `VEINHOLE.TEM`.
