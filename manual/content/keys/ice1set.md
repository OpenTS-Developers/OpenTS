---
key: Ice1Set
summary: First of the three tile sets with ice.
see_also: [Ice2Set, Ice3Set, IceShoreSet]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

A theater with [`IsIceGrowthEnabled=yes`](/keys/isicegrowthenabled/) needs this set, [`Ice2Set`](/keys/ice2set/) and [`Ice3Set`](/keys/ice3set/), directly one after the other. The game picks one of the three at random for each cell.

Each set has 64 tiles in this order:

| Tiles | Contents |
| --- | --- |
| 1 | Full ice with full ice on all sides |
| 2 to 16 | Full ice that borders on something else, but tile 2 is never used |
| 17 | Cracked ice, also used for full ice that stands alone |
| 18 to 64 | Edges of the ice in the water |

The tiles from 18 on need the land type `Water` in their tile files.
