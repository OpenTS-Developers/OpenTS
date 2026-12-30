---
key: NukeSilo
summary: Makes the building a missile silo, which launches the missiles of its superweapons.
section: superweapons#missiles
see_also: [SuperWeapon, WeaponType]
when_omitted:
  kind: value
  value: "no"
---

The building has to have the superweapon as its own `SuperWeapon` or `SuperWeapon2`. It isn't enough if one of its upgrades has it.

If several types of silos have the same superweapon, only the first one in `[BuildingTypes]` can launch it. So if each side has a different silo, give each one its own superweapon, with a different [`Action`](/keys/action/#scope-superweapontype).

The main image of the silo can show how it [opens and closes](/systems/building-animations/#animated-main-image).
