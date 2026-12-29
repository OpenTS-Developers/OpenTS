---
key: Spawns
scope: aircrafttype
label: Aircraft spawner
see_also: ["SpawnsNumber", "Spawner", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: none
---

`Spawns` names the aircraft type that an object launches and recovers, as an [aircraft spawner](/systems/aircraft-spawners/). It also needs [`SpawnsNumber`](/keys/spawnsnumber/) above zero and a weapon with [`Spawner=yes`](/keys/spawner/).

The named type needs a section with `Strength` above zero. Without one, the object has no aircraft and its `Spawner=yes` weapon never fires; the debug log names the type.

```ini title="rules.ini"
[CARRIER] ; example VehicleType
Spawns=HORNET
SpawnsNumber=3
```
