---
key: Slowdown
summary: How much longer the time between two puffs of smoke gets in each frame, in frames.
section: particle-systems#duration
see_also: [BehavesLike, SpawnFrames, SpawnCutoff, SpawnTranslucencyCutoff, WindEffect]
when_omitted:
  kind: value
  value: "0.0"
---

Use small values, because it is added in each frame and not only with each puff. With `.01`, the time between two puffs is one frame longer after 100 frames.

For each additional frame between puffs, new puffs rise 0.35 leptons per frame more slowly.

A negative number can crash the game.
