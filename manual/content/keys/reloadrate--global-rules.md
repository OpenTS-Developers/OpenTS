---
key: ReloadRate
scope: global-rules
label: Global reload interval
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: ".05"
---

```ini title="rules.ini"
[General]
ReloadRate=.1   ; one ammunition point every 90 frames
```

A [`UnitReload=yes`](/keys/unitreload/) building gives the aircraft docked with it one point of [`Ammo`](/keys/ammo/) per interval, unless the aircraft's type sets a positive [`ReloadRate`](/keys/reloadrate/#scope-aircrafttype). A building that is also [`UnitRepair=yes`](/keys/unitrepair/) repairs instead and never gives these points, as [the service order](/systems/repair/#unitreload-is-a-different-service) describes. The value is a fraction of a minute: the game multiplies it by 900 frames and truncates, so the default gives one point every 45 frames. The first point arrives one interval after the aircraft docks.

:::caution[Keep the interval at one frame or more]
A value below about `.0011`, including zero or a negative value, gives a zero-frame interval when it is used. The building then repeats the request every frame while the aircraft keeps reloading. Keep `ReloadRate` at `.0012` or above.
:::

It does not affect a weapon's delay between shots, or a vehicle that refills its ammunition by itself away from any building.
