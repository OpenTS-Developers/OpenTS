---
key: ReloadRate
scope: aircrafttype
label: Reload interval of a type
see_also: ["system:repair"]
when_omitted:
  kind: inherited
  note: The object uses the rules-wide ReloadRate under [General].
---

```ini title="rules.ini"
[MYAIRCRAFT]    ; an AircraftType registered in [AircraftTypes]
ReloadRate=.1   ; one ammunition point every 90 frames
```

A positive value sets how long an object of this type waits between ammunition points while a [`UnitReload=yes`](/keys/unitreload/) building rearms it. A value of `0` or less uses the [global interval](/keys/reloadrate/#scope-global-rules) instead. The value is a fraction of a minute: the game multiplies it by 900 frames and truncates.

A building that is also [`UnitRepair=yes`](/keys/unitrepair/) repairs instead and never gives these points, as [the service order](/systems/repair/#unitreload-is-a-different-service) describes. The setting does not affect a weapon's delay between shots.

:::caution[Keep the interval at one frame or more]
A positive value below about `.0011` truncates to zero frames. The building then repeats the request every frame while the object keeps reloading. Keep `ReloadRate` at `.0012` or above.
:::
