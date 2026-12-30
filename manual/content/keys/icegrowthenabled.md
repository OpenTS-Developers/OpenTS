---
key: IceGrowthEnabled
summary: Lets ice grow on this map, and cracked ice freeze again.
section: terrain#ice-growth
see_also: [TiberiumGrowthEnabled, VeinGrowthEnabled, IceSolidifyFrameTime]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, vehicles and explosions still damage the ice, but cracks don't freeze again until a trigger turns ice growth on.

It only works in a theater with [`IsIceGrowthEnabled=yes`](/keys/isicegrowthenabled/), by default only in snow.
