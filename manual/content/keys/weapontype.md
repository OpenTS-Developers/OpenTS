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

1-time missiles from triggers and crates don't use `WeaponType`. They always use the weapon `MultiLauncher`, or `ChemLauncher` for `Type=ChemMissile`, even if the superweapon has another one. Don't remove these two weapons, or the game crashes when such a missile is launched.
