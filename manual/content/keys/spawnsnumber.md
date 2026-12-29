---
key: SpawnsNumber
summary: How many aircraft an aircraft spawner has.
see_also: ["Spawns", "SpawnRegenRate", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "0"
---

An [aircraft spawner](/systems/aircraft-spawners/) starts with this many aircraft of its [`Spawns`](/keys/spawns/#scope-aircrafttype) type aboard and never has more. With `0`, it has none and its [`Spawner=yes`](/keys/spawner/) weapon never fires.

A value below `0` counts as `0`, and one above `100` as `100`.
