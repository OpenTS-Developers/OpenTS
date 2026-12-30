---
key: YVelocity
summary: Limit for the speed of sparks along the map's Y axis, in leptons per frame.
section: particle-systems#speed
see_also: ["XVelocity", "MinZVelocity", "ZVelocityRange", "BehavesLike"]
when_omitted:
  kind: value
  value: "1"
---

:::danger
With `0`, the game crashes when the first sparks appear. For sparks that don't fly along this axis, use `1`.
:::

The Y axis goes from the upper right to the lower left of the screen. The sparks fly in both directions, always a little slower than this limit. [`SpawnDirection`](/keys/spawndirection/) can then change their direction.
