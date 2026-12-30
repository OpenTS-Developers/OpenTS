---
key: SpawnTranslucencyCutoff
summary: New puffs of smoke are more translucent when the time between two gets longer than this, in frames.
section: particle-systems#duration
see_also: [BehavesLike, SpawnFrames, Slowdown, SpawnCutoff, Translucency]
when_omitted:
  kind: value
  value: "0.0"
---

With the default of `0`, every new puff is more translucent than its [`Translucency`](/keys/translucency/#scope-particletype). To turn this off, set it to the same value as [`SpawnCutoff`](/keys/spawncutoff/).

The difference is one step: `0` becomes `25`, `25` becomes `50`, and `50` becomes `75`. That is the highest one, so smoke with `Translucency=75` doesn't change.
