---
key: Duration
summary: Longest time that voxel debris exists, in frames.
section: debris#flight
see_also: ["IsMeteor", "Elasticity", "ExpireAnim"]
when_omitted:
  kind: value
  value: "30"
---

For a [meteor](/keys/ismeteor/#scope-voxelanimtype), it sets how far away it appears: the higher the value, the longer it falls. The game subtracts a random number from 0 to 19, so set it well above `20`, or some meteors explode as soon as they appear.
