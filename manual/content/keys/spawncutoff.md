---
key: SpawnCutoff
summary: The smoke ends when the time between two puffs gets longer than this, in frames.
section: [particle-systems#smoke, particle-systems#duration]
see_also: [BehavesLike, SpawnFrames, Slowdown, SpawnTranslucencyCutoff, Lifetime]
when_omitted:
  kind: value
  value: "0.0"
---

Always set it. With the default of `0`, or any other value below [`SpawnFrames`](/keys/spawnframes/), the smoke already ends in its first frame.
