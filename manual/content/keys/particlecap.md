---
key: ParticleCap
summary: Size of the bursts of a spark system, or the number of particles at which the light of a system is brightest.
section: [particle-systems#sparks, particle-systems#light]
see_also: [BehavesLike, SparkSpawnFrames, SpawnSparkPercentage, OneFrameLight, LightSize]
when_omitted:
  kind: value
  value: "50"
---

:::danger
With `1` or `0`, a spark system crashes the game.
:::

Each burst has a random number of sparks, from half of this value up to almost all of it. With `50`, that is 25 to 49.

In all other systems, it doesn't limit the number of particles. It only affects the light of [`OneFrameLight=yes`](/keys/oneframelight/). Set it to about the number of particles that are visible at the same time.
