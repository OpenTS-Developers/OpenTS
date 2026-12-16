---
key: WaterCrateImg
summary: The OverlayType used for a random crate placed on water.
see_also: [WoodCrateImg, WaterCrate, "system:crates"]
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[CrateRules]
WaterCrateImg=WCRATE   ; example OverlayType with Crate=yes, listed in [OverlayTypes]
```

With `WaterCrateImg` set, a random crate whose cell has the `Water` land type uses this overlay and stays on that cell. A random crate on any other land type uses the [`WoodCrateImg`](/keys/woodcrateimg/) overlay. The water cell must pass the same [placement tests](/systems/crates/#where-a-random-crate-can-land) as a cell on land, with the `Float` speed type in place of tracked vehicles; a ship on the cell, for example, keeps the crate from appearing.

With no OverlayType named, `none` or `<none>`, a random crate drawn on water moves to one of the closest cells that is unoccupied, has no overlay, and can be crossed by tracked vehicles, and uses the `WoodCrateImg` overlay there. If no such cell lies within 31 cells, the engine draws another random cell. The shipped rules name no water crate overlay, so their random crates appear only on land.

Outside a campaign, a crate on water gives money in place of any result whose [`[Powerups]`](/formats/powerups/) entry does not allow water, whichever overlay the crate uses. In a campaign, a collected crate of this overlay gives the [`WaterCrate`](/keys/watercrate/) result.

The OverlayType must set [`Crate=yes`](/keys/crate/) for crates placed with it to be collected. Name an overlay that [`CrateImg`](/keys/crateimg/) and `WoodCrateImg` do not name: if either names the same one, every campaign crate of that overlay gives the `WaterCrate` result, as [In a campaign](/systems/crates/#in-a-campaign) explains.
