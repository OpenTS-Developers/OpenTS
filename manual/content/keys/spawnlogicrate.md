---
key: SpawnLogicRate
summary: How often, in game frames, an aircraft spawner decides what its aircraft do.
see_also: ["SpawnSpawnRate", "SpawnReloadRate", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "10"
---

An [aircraft spawner](/systems/aircraft-spawners/) takes up a new target, launches aircraft, sends them to attack, calls them back and replaces lost ones only once every this many frames. A lower value makes it react sooner. Docking is the exception: it is checked every frame.

A value below `1` counts as `1`.
