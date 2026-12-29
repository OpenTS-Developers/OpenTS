---
key: CrateImg
summary: Overlay of the crates that give what SilverCrate sets in missions.
section: crates#campaign-crates
when_omitted:
  kind: value
  value: none
---

If [`WoodCrateImg`](/keys/woodcrateimg/) or [`WaterCrateImg`](/keys/watercrateimg/) has the same overlay, [`SilverCrate`](/keys/silvercrate/) has no effect, and the crate gives what [`WoodCrate`](/keys/woodcrate/) or [`WaterCrate`](/keys/watercrate/) sets. To use all of them, [add an overlay](/systems/terrain/#overlays) with [`Crate=yes`](/keys/crate/).

In skirmish and multiplayer, crates with this overlay give something random like all others. The game normally doesn't place them by itself, so put them on the map.
