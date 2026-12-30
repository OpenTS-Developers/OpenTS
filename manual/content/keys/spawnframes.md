---
key: SpawnFrames
summary: Time between two puffs of smoke or two flames, in frames.
section: particle-systems#smoke
see_also: [BehavesLike, Slowdown, SpawnCutoff, SpawnTranslucencyCutoff, NaturalParticleSystem]
when_omitted:
  kind: value
  value: "1"
---

For smoke, this is the time at the start, and [`Slowdown`](/keys/slowdown/) can make it longer. For flames, it doesn't change. But while the unit or building that fires them turns toward its target, there is also a flame every 3 frames.

:::danger
With `0`, the game crashes when the smoke or the flames start.
:::
