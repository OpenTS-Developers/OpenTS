---
key: ReloadRate
scope: aircrafttype
label: Aircraft type override
see_also: ["system:repair"]
when_omitted:
  kind: inherited
  note: The aircraft uses ReloadRate from [General].
---

```ini title="rules.ini"
[MYAIRCRAFT]    ; Replace with an ID from [AircraftTypes]
ReloadRate=.1   ; 90 frames
```

Set `ReloadRate` on an aircraft type to change how often a [rearming building](/keys/unitreload/) tries to restore one shot. A positive value overrides the [global interval](/keys/reloadrate/#scope-global-rules). Set it to `0` or a negative value to use the global interval.

Setting `ReloadRate` on a building does not change how fast it rearms visiting aircraft. Vehicles, infantry, and buildings do not use this setting to replenish their own ammunition.
