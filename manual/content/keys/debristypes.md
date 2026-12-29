---
key: DebrisTypes
summary: Voxel debris that the unit or building throws when it is destroyed, instead of the animations in MetallicDebris.
section: debris#debris
see_also: [MaxDebris, DebrisMaximums, MetallicDebris, ExplosiveVoxelDebris]
when_omitted:
  kind: value
  value: ""
---

Put the most important pieces first. The later ones are skipped when the others have used up [`MaxDebris`](/keys/maxdebris/).

Animations, such as `DBRIS1LG`, don't work here: they would be invisible. They belong in [`MetallicDebris`](/keys/metallicdebris/).

To go back to `MetallicDebris` in a map or another later file, set `DebrisTypes=none`. An empty value doesn't change the list.
