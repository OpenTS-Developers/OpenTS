---
title: Allow crates to appear on water
category: feature
release: 0.3.0
breaking: true
migration:
- Add `yes` as the third field of each type in `[Powerups]` of `rules.ini` that crates on water should still give in skirmish and multiplayer, as in `Armor=33,ARMOR,yes,2`.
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

With [`WaterCrateImg`](/keys/watercrateimg/) in `[CrateRules]`, random crates can appear on water. In missions, [`WaterCrate`](/keys/watercrate/) sets what a crate with this overlay gives. Each type in [`[Powerups]`](/formats/powerups/) can now have a third field, `yes` or `no`, for whether it can appear on water, as in Red Alert 2.

In skirmish and multiplayer, a crate that is picked up on water now gives money unless its type has `yes` in this field. The original rules don't have the field, so a crate that a map places on water only gives money there.
