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

An aircraft spends one round of [`Ammo`](/keys/ammo/) when it starts a salvo. It can finish that salvo even if the first shot used its last round. The aircraft forfeits any remaining shots if it changes targets, loses its target or stops attacking.

```ini title="rules.ini"
[ORCA]
Salvo=3
```

An Orca with this setting can fire three missiles per round, regardless of [`Burst`](/keys/burst/). With `Burst=2`, the first salvo consists of a pair of missiles and the first missile of the next burst.

For a hovering aircraft, [`CurleyShuffle`](/keys/curleyshuffle/) determines whether it moves between salvos. Picking a new firing position ends the current salvo.

For a strafing aircraft, the salvo size limits the number of firing attempts per pass. After the first shot, attempts count even when the target is out of range. The weapon's [reload delay](/keys/rof/#scope-weapontype) limits how often the aircraft can try again, even within a burst.
