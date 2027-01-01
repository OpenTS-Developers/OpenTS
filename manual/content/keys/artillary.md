---
key: Artillary
summary: Makes the building a deployed artillery unit. Its vehicle turns north before it deploys.
section: [deploying#special-types, deploying#turret-and-barrel]
see_also: [DeploysInto, UndeploysInto, StartPitch, StartFacing, TurretAnimIsVoxel]
when_omitted:
  kind: value
  value: "no"
---

Only this spelling works. `Artillery` has no effect.

A player's vehicle that deploys into this building doesn't retaliate, not even with [`DeployToFire=yes`](/keys/deploytofire/).

With [`TurretAnimIsVoxel=yes`](/keys/turretanimisvoxel/), the turret is also visible while the building deploys and undeploys, so don't draw a turret in the [`Buildup`](/keys/buildup/). On other buildings, a voxel turret is hidden during that time.
