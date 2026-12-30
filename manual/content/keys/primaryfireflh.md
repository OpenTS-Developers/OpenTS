---
key: PrimaryFireFLH
summary: The point from which the primary weapon fires.
section: weapons#firing-position
see_also: ["Primary", "Elite", "PBarrelLength", "PBarrelThickness", "TurretOffset", "SecondaryFireFLH"]
when_omitted:
  kind: value
  value: 0,0,0
---

The first and third numbers also set the point around which a voxel barrel is raised. On a building, this depends on [`TurretNotExportedOnGround`](/keys/turretnotexportedonground/).

An [`Elite`](/keys/elite/) weapon fires from the same position.
