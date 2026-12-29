---
key: SpawnReloadRate
summary: How many game frames an aircraft spawner takes to rearm and repair an aircraft that has docked.
see_also: ["SpawnRegenRate", "Ammo", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "0"
---

An aircraft that docks with its [aircraft spawner](/systems/aircraft-spawners/) stays aboard for this many frames. It then regains all its ammunition and strength at once and can launch again at the spawner's next [decision](/keys/spawnlogicrate/).

A negative value counts as `0`. [`ReloadRate`](/keys/reloadrate/) has no effect on this delay.
