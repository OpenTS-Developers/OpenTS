---
key: WaterCrate
summary: The crate result delivered by a WaterCrateImg crate in a campaign.
see_also: [WoodCrate, SilverCrate, "system:crates"]
when_omitted:
  kind: value
  value: Money
---

`WaterCrate` is the result of every campaign crate whose overlay is the one [`WaterCrateImg`](/keys/watercrateimg/) names, on water or on land. Campaign crates are not drawn at random, and the [`[Powerups]`](/formats/powerups/) water field does not apply to them. Outside a campaign this setting is not used.

The value is one of the [crate result](/reference/enums/crate/) tokens. An unrecognized token gives `Money`.

When `WaterCrateImg` names the same OverlayType as [`WoodCrateImg`](/keys/woodcrateimg/) or [`CrateImg`](/keys/crateimg/), every campaign crate of that overlay gives this result. [In a campaign](/systems/crates/#in-a-campaign) explains why.
