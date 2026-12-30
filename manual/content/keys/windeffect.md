---
key: WindEffect
summary: How much smoke or gas drifts with the wind. 0 turns it off.
section: particle-systems#wind
see_also: ["BehavesLike", "Velocity", "WindDirection"]
when_omitted:
  kind: value
  value: "0"
---

With the same value, smoke drifts up to ten times as fast as gas. For gas, `4` and `5` have the same effect, and so do `6` to `10`.

For smoke, you can also use higher numbers. With a negative value, it drifts against the wind.

:::danger
Don't set it above `10` for `Gas` and `WeakGas`, or the game crashes when the gas appears.
:::
