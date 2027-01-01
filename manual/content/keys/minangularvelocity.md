---
key: MinAngularVelocity
summary: How fast voxel debris turns while it flies, in degrees per frame.
section: debris#flight
see_also: ["MaxAngularVelocity", "Duration"]
when_omitted:
  kind: value
  value: "-1"
---

For debris that doesn't visibly turn, set this and [`MaxAngularVelocity`](/keys/maxangularvelocity/) to `0.01`. A value of `0` is ignored if an earlier file has set another one.
