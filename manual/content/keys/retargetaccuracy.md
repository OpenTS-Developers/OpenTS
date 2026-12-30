---
key: RetargetAccuracy
summary: Chance that each new projectile keeps the original target when a projectile splits.
section: projectile-flight#splitting
see_also: [Splits, AirburstWeapon, Cluster]
when_omitted:
  kind: value
  value: "0"
---

The random targets are the original target and other units and buildings within 5 cells of it. If there are fewer of these than new projectiles, random cells around the target are added.

The random targets can also be the player's own and allied units and buildings, and even aircraft or submerged units that the new projectiles couldn't be fired at.

If the target is already destroyed when the projectile splits, or is a place on the ground, the random targets are around the projectile instead.
