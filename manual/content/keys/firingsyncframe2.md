---
key: FiringSyncFrame2
summary: The countdown value at which the second primary-burst round leaves a vehicle or voxel aircraft.
see_also: ["FiringSyncFrame1", "FiringFrames", "Burst"]
when_omitted:
  kind: value
  value: "-1"
---

This setting times the second round of a primary-weapon [`Burst`](/keys/burst/) to the firing animation, as [`FiringSyncFrame1`](/keys/firingsyncframe1/) does for the first round. It applies to SHP and voxel vehicles and to voxel aircraft with a valid firing range. The first page explains the countdown and which weapons it covers. A weapon with `Burst=1` has no second round, so this setting has no effect.

When both settings are used, give this key the lower value to release both rounds during one animation. The countdown only falls, so a higher value has already passed when the first round leaves.

Rounds after the second are not tied to the animation.

:::caution[Use a countdown value the animation reaches]
Use a value from `0` through `2 × FiringFrames − 1`, or leave it at `-1`. The countdown never matches any other value, so the second round is not released.
:::
