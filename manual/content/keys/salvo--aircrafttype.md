---
key: Salvo
scope: aircrafttype
label: Aircraft type
summary: How many shots an aircraft can fire per round of ammunition.
when_omitted:
  kind: value
  value: "-1"
  note: Zero and negative values allow five firing attempts per strafing pass or two shots per hovering salvo.
---

Set `Salvo` to a positive number to limit how many shots a hovering aircraft can fire per salvo or how many times a strafing aircraft can try to fire per pass.

An aircraft spends one round of [`Ammo`](/keys/ammo/) when it starts a salvo. It can finish that salvo even if the first shot used its last round. The aircraft forfeits any remaining shots if it changes targets, loses its target or stops attacking.

```ini title="rules.ini"
[ORCA]
Salvo=3
```

An Orca with this setting can fire three missiles per round, regardless of [`Burst`](/keys/burst/). With `Burst=2`, the first salvo consists of a pair of missiles and the first missile of the next burst.

[`AttackController`](/keys/attackcontroller/) determines whether an aircraft hovers or strafes, and whether a hovering aircraft moves between salvos. Picking a new firing position ends the current salvo.

After the first shot of a strafing pass, attempts count even when the target is out of range. The weapon's [reload delay](/keys/rof/#scope-weapontype) limits how often the aircraft can try again, even within a burst.
