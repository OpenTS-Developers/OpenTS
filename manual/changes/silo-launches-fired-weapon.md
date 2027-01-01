---
title: Fix missile silos launching the wrong missile
category: fix
release: 0.2.0
targets:
- type: system
  id: superweapons
  effect: changed
- type: key
  id: NukeSilo
  effect: changed
credit: [ZivDero]
---

A [missile silo](/systems/superweapons/#missiles) launched the wrong missile if the list `[SuperWeaponTypes]` had a different order than in the original game, or if there were two missile superweapons with the same [`Type`](/keys/type/#scope-superweapontype). Now it launches the [`WeaponType`](/keys/weapontype/) of the superweapon that was used, even for `Type=ChemMissile`.
