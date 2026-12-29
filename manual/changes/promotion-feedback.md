---
title: Add settings for sounds, an EVA message and flashing when a unit is promoted
category: feature
release: 0.2.0
targets:
- type: system
  id: veterancy
  effect: changed
- type: key
  id: UpgradeVeteranSound
  effect: added
- type: key
  id: UpgradeEliteSound
  effect: added
- type: key
  id: VoxUnitPromoted
  effect: added
- type: key
  id: VeteranFlashTimer
  effect: added
- type: key
  id: EliteFlashTimer
  effect: added
credit:
- JoyfulShush
- ZivDero
---

When a unit or building of the player gets promoted, it can now play a sound and flash, and EVA can announce it. Other players don't notice this. Without the new settings, there is no sound and no flashing:

- [`UpgradeVeteranSound`](/keys/upgradeveteransound/) and [`VeteranFlashTimer`](/keys/veteranflashtimer/) for a promotion to veteran
- [`UpgradeEliteSound`](/keys/upgradeelitesound/) and [`EliteFlashTimer`](/keys/eliteflashtimer/) for a promotion to elite, even directly from rookie
- [`VoxUnitPromoted`](/keys/voxunitpromoted/), the EVA message for both

This applies to promotions by kills, veteran crates and armories. It doesn't apply to units from [`InitialVeteran`](/keys/initialveteran/), reinforcements with a [`VeteranLevel`](/keys/veteranlevel/), drop pods, the [Make Elite](/mapping/actions/taction-make-elite/) action and units that a map places with experience, or to units that only rise from below rookie to rookie.

If a unit or building sees farther at its new rank, the larger area is now revealed immediately.

ZivDero is credited for the original implementation of this feature in Vinifera.
