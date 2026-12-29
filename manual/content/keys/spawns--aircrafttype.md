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

A type cannot launch its own type. When `Spawns` names the type itself, or an aircraft whose own `Spawns` leads back to it, every type in that loop has no aircraft and its `Spawner=yes` weapon never fires. The debug log names each of them.

```ini title="rules.ini"
[CARRIER] ; example VehicleType
Spawns=HORNET
SpawnsNumber=3
```
