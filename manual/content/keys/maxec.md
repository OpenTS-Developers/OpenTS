---
key: MaxEC
summary: Minimum lifetime of the particle, in frames.
section: particle-systems#particles
see_also: ["MaxDC", "DeleteOnStateLimit", "NextParticle", "BehavesLike"]
when_omitted:
  kind: value
  value: "1"
---

Each particle lasts a random time between this value and nearly twice as long. In the trail of a railgun, it lasts at most 9 frames longer than this value. With the default of `1`, most particles disappear before anyone sees them.

Some disappear earlier: sparks that hit something, flames that stop or get to rising ground, and particles with [`DeleteOnStateLimit=yes`](/keys/deleteonstatelimit/) at the end of their animation.

:::danger
Set it to `1` or more. With `0`, the game usually crashes when the particle appears.
:::
