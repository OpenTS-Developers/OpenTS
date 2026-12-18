---
key: Salvo
scope: aircrafttype
label: Aircraft type
summary: How many shots an aircraft fires from one ammo charge.
when_omitted:
  kind: value
  value: "-1"
  note: The aircraft uses the default shot count for its attack style and primary weapon burst.
---

`Salvo` sets the total projectile shots an aircraft fires from one ammo charge. A positive value replaces the default count for both strafing and non-strafing attacks. When the value is omitted or non-positive, the default count includes the primary weapon's burst shots.

```ini title="rules.ini"
[ORCA]
Salvo=6
```

An aircraft with `Salvo=6` spends one ammo charge when it starts a six-shot salvo. A value of `0` or a negative value uses five shots for a strafing aircraft or two shots for another aircraft, multiplied by the primary weapon's [`Burst`](/keys/burst/).

`Salvo` counts projectile shots, while [`Burst`](/keys/burst/) controls their grouping and short delays. The salvo count does not round to a multiple of `Burst`: `Salvo=5` with `Burst=2` fires five shots, so the salvo ends after two complete bursts and the first shot of the next burst. The next salvo continues the weapon's burst sequence.
