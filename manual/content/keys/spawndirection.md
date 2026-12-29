---
key: SpawnDirection
summary: Direction in which a spark system throws its sparks.
section: particle-systems#speed
see_also: [BehavesLike, ParticleCap, SparkSpawnFrames, DefaultFirestormExplosionSystem]
when_omitted:
  kind: value
  value: "0,0,0"
---

X is toward the lower right of the screen, and Y toward the lower left.

It changes the direction of the sparks, but not their speed. The higher the numbers are compared with the velocities of the particle, the closer together the sparks fly.

The direction doesn't turn with the unit.
