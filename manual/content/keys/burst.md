---
key: Burst
summary: How many shots the weapon fires before it has to reload.
section: weapons#bursts
see_also: ["ROF", "BurstDelay0", "PrimaryFireFLH", "VoxelBarrelOffsetToBarrelEnd", "FiringSyncFrame1"]
when_omitted:
  kind: value
  value: "1"
---

With `0` or a negative number, the weapon fires one shot. From the fifth shot on, the delay to the next one is always 3 to 5 frames.

Some weapons and units don't fire that fast:

- Weapons with [`IsSonic`](/keys/issonic/), [`IsRailgun`](/keys/israilgun/), [`UseFireParticles`](/keys/usefireparticles/) or [`UseSparkParticles`](/keys/usesparkparticles/) wait for the full [`ROF`](/keys/rof/#scope-weapontype) after each shot.
- Infantry has to play its whole firing animation for each shot, even if the delay is shorter.

Don't set a `Burst` for buildings with [`Ammo`](/keys/ammo/) above `1`. They fire their rounds nearly every frame anyway.
