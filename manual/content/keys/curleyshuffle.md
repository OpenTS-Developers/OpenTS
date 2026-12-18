---
key: CurleyShuffle
summary: Whether an attacking aircraft moves to a new firing position after each salvo.
when_omitted:
  kind: value
  value: "no"
---

`CurleyShuffle` decides whether an attacking aircraft fires from one position or moves between salvos. It matters only while the aircraft is in range of its target and is not strafing.

- With `CurleyShuffle=no`, the aircraft stays at its firing position and starts another salvo there until it loses the target, the target leaves range or it runs out of ammunition. If it is not facing the target, it turns where it is.
- With `CurleyShuffle=yes`, the aircraft completes its [`Salvo`](/keys/salvo/#scope-aircrafttype) at each position, then picks a new position and flies there. If it is not facing the target, it moves to a new position instead of turning.

An aircraft that is out of range of its target picks a new position under either setting.

An attacking aircraft spends one round of [`Ammo`](/keys/ammo/) when it starts each salvo. With `CurleyShuffle=yes`, it starts the next salvo only after moving to a new firing position. With `CurleyShuffle=no`, it starts successive salvos at the same position while the target remains eligible.

An aircraft strafes when the projectile of its primary weapon has a [`ROT`](/keys/rot/#scope-bullettype) of `1` or less and is not [`Inviso=yes`](/keys/inviso/). A strafing run ignores `CurleyShuffle`. It fires its configured [`Salvo`](/keys/salvo/#scope-aircrafttype), or the default five shots multiplied by the primary weapon's [`Burst`](/keys/burst/), and spends one round per salvo.
