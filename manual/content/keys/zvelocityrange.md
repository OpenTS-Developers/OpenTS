---
key: ZVelocityRange
summary: Limit for the random addition to the upward speed of sparks, in leptons per frame.
section: particle-systems#speed
see_also: ["MinZVelocity", "XVelocity", "YVelocity", "BehavesLike"]
when_omitted:
  kind: value
  value: "1"
---

:::danger
With `0`, the game crashes when the first sparks appear. If all of them should start with the speed in [`MinZVelocity`](/keys/minzvelocity/), use `1`.
:::

The addition is always less than this value: `15` adds 0 to 14.
