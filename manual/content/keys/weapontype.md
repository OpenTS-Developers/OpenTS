---
key: WeaponType
summary: The weapon that a missile silo launches for this superweapon.
section: superweapons#missiles
see_also: [NukeSilo, Projectile, Warhead]
when_omitted:
  kind: value
  value: none
---

:::danger
A superweapon with `Type=MultiMissile` or `Type=ChemMissile` needs a `WeaponType`, and this weapon needs a `Projectile` and a `Warhead`. Otherwise, the game crashes when a silo launches the missile.
:::

The [`Damage`](/keys/damage/#scope-weapontype) of the weapon has no effect, because a missile from a silo always deals `200` points of damage. To change what it does, use the [`Verses`](/keys/verses/) of the warhead, or the `Damage` of the [`AirburstWeapon`](/keys/airburstweapon/) if the missile splits.

1-time missiles from triggers and crates don't use `WeaponType`. They always use the weapon `MultiLauncher`, or `ChemLauncher` for `Type=ChemMissile`, with its `Damage`. Don't remove these two weapons, or the game crashes when such a missile is launched.
