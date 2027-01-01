---
title: Add the list [Weapons], so that the game always reads the settings of the weapons in it
category: feature
release: 0.2.0
targets:
- type: format
  id: rules-registries
  effect: changed
credit: [ZivDero, CCHyper]
---

A rules file, such as `rules.ini` or `firestrm.ini`, can now have a [`[Weapons]`](/formats/rules-registries/#new-types) list. The game reads the sections of all weapons in it, even if no unit uses them. Before, a weapon that is only used by the game itself or in [`AirburstWeapon`](/keys/airburstweapon/) of a projectile only had default settings, because the game didn't read its section unless a unit or building also had it as a weapon. If none had it, the [mobile EMP](/systems/emp-pulse/#mobile-emp), which uses `MobileEMPulseWeapon`, had no effect, and the Multi-Missile crashed the game when its `MultiCluster` split.

If you add a `[Weapons]` list, check the trigger action [Do Explosion At](/mapping/actions/taction-do-explosion/) in your maps, because it can now use a different weapon. It stores the number of the weapon. The weapons in the list of `rules.ini` now have the first numbers, in the order of the list, and all others come after them. Before, all weapons were numbered in the order in which other settings first used them.
