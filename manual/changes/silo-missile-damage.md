---
title: Missiles from a silo now have the damage of their weapon instead of 200
category: balance
release: 0.3.0
targets:
- type: key
  id: Damage
  scope: weapontype
  effect: changed
- type: key
  id: WeaponType
  effect: changed
- type: system
  id: superweapons
  effect: changed
breaking: true
migration:
- If the missiles of your silos should do as much damage as before, set `Damage=200` in `rules.ini` on the weapon in the `WeaponType` of each superweapon with `Type=MultiMissile` or `Type=ChemMissile`. If a map or a later file changes the `Damage` of this weapon, set it there too. On `[MultiLauncher]` and `[ChemLauncher]`, this also changes the missiles from triggers and crates.
credit:
- ZivDero
---

A missile from a [silo](/systems/superweapons/#missiles) always had 200 damage, regardless of the [`Damage`](/keys/damage/#scope-weapontype) of its weapon. Missiles from triggers and crates already used it.
