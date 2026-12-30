---
key: Anim
summary: Animation that plays where the weapon fires, such as a muzzle flash. Can be one animation, or one for each direction.
section: weapons#firing-effects
see_also: ["Report", "PrimaryFireFLH"]
when_omitted:
  kind: value
  value: ""
---

For a different animation in each direction, list 8, 16, 32 or 64 of them. The first is for shots that go straight up on the screen, which is northwest on the map, and the others follow clockwise. From a list of any other length, only the first animation is used.

With `none`, the weapon has no animation.
