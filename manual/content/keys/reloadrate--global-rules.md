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
ReloadRate=.05   ; 45 frames
```

`ReloadRate` in `[General]` sets the reload interval for aircraft without a positive [type override](/keys/reloadrate/#scope-aircrafttype). The same interval applies before the first [reload attempt](/systems/repair/#unitreload-is-a-different-service) and between later attempts.

`ReloadRate` does not affect the delay between shots or the time a vehicle takes to reload.
