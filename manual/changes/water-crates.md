---
title: Place crates on water
category: feature
release: 0.3.0
breaking: true
migration:
- Add `yes` as the third field of each `[Powerups]` entry whose result a crate collected on water should still give outside a campaign, as in `Armor=33,ARMOR,yes,0.5`.
targets:
- type: key
  id: WaterCrateImg
  effect: added
- type: key
  id: WaterCrate
  effect: added
- type: format
  id: powerups
  effect: changed
- type: system
  id: crates
  effect: changed
credit:
- ZivDero
---

`[CrateRules]` can now set `WaterCrateImg` to an OverlayType for random crates that land on water, and `WaterCrate` to the result such a crate gives in a campaign. A `[Powerups]` entry can take a Red Alert 2 water field of `yes` or `no` before its number.

Outside a campaign, a crate collected on water now gives money in place of any result whose `[Powerups]` entry does not set the water field to `yes`. The shipped rules set no water field, so a crate a map places on water pays money in skirmish and network games.
