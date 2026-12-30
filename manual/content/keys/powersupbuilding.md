---
key: PowersUpBuilding
summary: Makes the building an upgrade that is placed on the given building.
section: base-adjacency#upgrades
when_omitted:
  kind: value
  value: none
---

Don't set a [`Foundation`](/keys/foundation/#scope-buildingtype) for the upgrade. With the default of `1x1`, players can click any cell of the building to place it.

The upgrade that was placed first can stop the building from firing, even its own weapon. The building only fires if this upgrade has a `Primary`, and either the same weapon as `Secondary` or a [`Burst`](/keys/burst/) above `1` on one of the two. This doesn't apply to buildings with [`SAM=yes`](/keys/sam/), or to a wall tower whose upgrade has [`PowersUpToLevel`](/keys/powersuptolevel/) `2` or `3`.

Only set [`Turret=yes`](/keys/turret/) on upgrades for the [`WallTower`](/keys/walltower/). On other buildings, you don't see a new turret, and when the upgrade is sold, the power and weapons of the other upgrades are lost too.
