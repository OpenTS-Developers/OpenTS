---
key: DeaccelerationFactor
summary: How hard a vehicle brakes before its destination and on slower terrain.
section: movement-and-terrain#speeding-up-and-braking
see_also: ["Accelerates", "AccelerationFactor", "SlowdownDistance"]
when_omitted:
  kind: value
  value: ".002"
---

The value isn't on the same scale as [`AccelerationFactor`](/keys/accelerationfactor/), because it is multiplied by the vehicle's [`Speed`](/keys/speed/#scope-aircrafttype). Fast vehicles brake harder with the same value:

```text
share of full speed lost per frame = about 2.56 × Speed × DeaccelerationFactor
```

For example, a vehicle with `Speed=10` and the default of `.002` loses about 5% of its full speed per frame. With `0`, the vehicle doesn't brake. Don't use negative values, because they make it speed up instead.
