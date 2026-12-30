---
key: Lifetime
summary: Time after which the particle system creates no more particles, in frames.
section: particle-systems#particles
see_also: [BehavesLike, SpawnCutoff, SparkSpawnFrames]
when_omitted:
  kind: value
  value: "-1"
---

With `0` or a negative number, there is no limit. When the system ends then depends on its `BehavesLike`:

| `BehavesLike` | End without a `Lifetime` |
| --- | --- |
| `Smoke` | At its [`SpawnCutoff`](/keys/spawncutoff/). Without a [`Slowdown`](/keys/slowdown/), it normally doesn't end |
| `Fire` | When the weapon [stops firing](/systems/firing-geometry/#fire-weapons) |
| `Spark` | After [`SparkSpawnFrames`](/keys/sparkspawnframes/). A shorter `Lifetime` normally doesn't change that |
| `Railgun` | Immediately, because the whole trail appears in one frame. `Lifetime` has no effect |
| `Gas`, `WeakGas`, `Web` | Never |

Set at least `Lifetime=1` on `WeakGas` and `Web` systems. Each explosion creates new ones, and without a `Lifetime`, they are only removed at the end of the match, long after their particles are gone. A low value doesn't shorten the time that the gas or web is visible.

:::danger
Don't set a `Lifetime` on [`[GasCloudSys]`](/systems/particle-systems/#gas). Once the lifetime ends and all the gas is gone, the game crashes the next time gas appears.
:::
