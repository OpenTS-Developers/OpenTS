---
key: PrimaryFirePixelOffset
summary: Makes all shots of a building start from a fixed point on its image.
section: weapons#fixed-firing-point
see_also: ["PrimaryFireFLH", "BarrelAnimIsVoxel", "TurretAnimX", "Primary"]
when_omitted:
  kind: value
  value: 65535,65535
---

It replaces [`PrimaryFireFLH`](/keys/primaryfireflh/), [`SecondaryFireFLH`](/keys/secondaryfireflh/) and the settings for the barrel, even for a building with [`BarrelAnimIsVoxel=yes`](/keys/barrelanimisvoxel/).

The point is always on the ground: a shot that seems to start at the top of a tower starts on the ground behind it. This doesn't matter for a laser, but a projectile flies to the target from there. Use `PrimaryFireFLH` for projectiles, because its third number sets the height.
