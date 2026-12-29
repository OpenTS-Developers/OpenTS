---
key: Splits
summary: Makes the projectile split into several new ones when it explodes.
section: projectile-flight#splitting
see_also: [Airburst, AirburstWeapon, Cluster, RetargetAccuracy]
when_omitted:
  kind: context-dependent
  note: "The value of `Airburst` in the same section, so `Airburst=yes` alone makes the projectile split."
---

A projectile with [`Airburst=yes`](/keys/airburst/) splits by default. Give it an [`AirburstWeapon`](/keys/airburstweapon/) or set `Splits=no`, or the game crashes when it explodes.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the projectile, or it is reset to the value of `Airburst`.
