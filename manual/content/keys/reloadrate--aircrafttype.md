---
key: ReloadRate
scope: aircrafttype
label: Aircraft reload interval
see_also: ["system:repair"]
when_omitted:
  kind: inherited
  note: The aircraft uses the rules-wide ReloadRate under [General].
---

```ini title="rules.ini"
[MYAIRCRAFT]    ; an AircraftType registered in [AircraftTypes]
ReloadRate=.1   ; one ammunition point every 90 frames
```

A positive value sets how long an aircraft of this type waits between ammunition points while docked at a [`UnitReload=yes`](/keys/unitreload/) building. A value of `0` or less uses the [global interval](/keys/reloadrate/#scope-global-rules) instead. The value is a fraction of a minute: the game multiplies it by 900 frames and truncates.

A building that is also [`UnitRepair=yes`](/keys/unitrepair/) repairs instead and never gives these points, as [the service order](/systems/repair/#unitreload-is-a-different-service) describes. The setting does not affect a weapon's delay between shots.

:::caution[Keep the interval at one frame or more]
A positive value below about `.0011` truncates to zero frames. The building then repeats the request every frame while the aircraft keeps reloading. Keep `ReloadRate` at `.0012` or above.
:::
