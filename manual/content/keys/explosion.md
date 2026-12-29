---
key: Explosion
summary: The explosion animations of a vehicle, aircraft or building that is destroyed.
section: destruction-and-debris#explosions
see_also: [ScrapExplosion, ScrapMetal, Explodes, DebrisTypes, MaxDebris, FirestormWarhead, Ammo]
when_omitted:
  kind: value
  value: ""
---

Put the biggest explosion last. Vehicles with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) or the [ability](/systems/veterancy/#abilities) `EXPLODES` always play the last animation, unless they have run out of [`Ammo`](/keys/ammo/).

Large buildings don't need larger animations, because one plays in each cell.

If a vehicle has no explosion animation, the [Tiberium that it carries](/systems/tiberium/#harvester-explosions) doesn't explode either.

An aircraft that is shot down in the air plays the animation where it was hit. You can't change the explosion on the ground for a single type, because all aircraft use the warhead in [`C4Warhead`](/keys/c4warhead/) there.
