---
key: IsMobileEMP
summary: Makes the vehicle cause an EMP around itself when it deploys.
section: emp-pulse#mobile-emp
when_omitted:
  kind: value
  value: "no"
---

If the vehicle loses its charge without causing an EMP, check the weapon `MobileEMPulseWeapon`: it has to be listed in `[Weapons]`, and it needs a [`Projectile`](/keys/projectile/), a [`Warhead`](/keys/warhead/#scope-weapontype) and a [`Damage`](/keys/damage/#scope-weapontype) above `0`.
