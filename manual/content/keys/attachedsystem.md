---
key: AttachedSystem
summary: Particle system that follows voxel debris, such as a trail of smoke.
section: debris#flight-effects
see_also: ["TrailerAnim", "Duration", "StartSound"]
when_omitted:
  kind: value
  value: none
---

:::danger
If the particle system ends before the debris does, the game can crash. Don't set a [`Lifetime`](/keys/lifetime/) or [`Slowdown`](/keys/slowdown/) on it, and set its [`SpawnCutoff`](/keys/spawncutoff/) at least as high as its [`SpawnFrames`](/keys/spawnframes/).
:::

Use a particle system with [`BehavesLike=Smoke`](/keys/behaveslike/#scope-particlesystemtype). Others don't follow the debris, and some of them can crash the game in the same way.

Don't use it for meteors, because the smoke appears far away from them. A meteor that is an [animation](/keys/ismeteor/#scope-animtype) can leave a trail with [`TrailerAnim`](/keys/traileranim/#scope-animtype).
