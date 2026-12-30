---
key: IsMeteor
scope: voxelanimtype
label: Voxel animations
summary: Makes the debris fly in from a distance as a meteor, instead of being thrown up. Needs a negative MinZVel.
section: debris#meteors
see_also: ["MinZVel", "MaxZVel", "MaxXYVel", "Spawns", "SpawnCount", "CraterLevel", "Duration"]
when_omitted:
  kind: value
  value: "no"
---

The meteor starts about [`Duration`](/keys/duration/) frames of flight away from its target. So with a higher speed or a longer `Duration`, it comes from farther away.
