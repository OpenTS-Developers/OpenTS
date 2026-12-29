---
key: SpawnSpawnRate
summary: The least number of game frames between two launches of an aircraft spawner.
see_also: ["SpawnLogicRate", "SpawnsNumber", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "20"
---

After an [aircraft spawner](/systems/aircraft-spawners/) launches an aircraft, it waits at least this many frames before launching the next one of the wave.

Aircraft launch only when the spawner makes a [decision](/keys/spawnlogicrate/), so the wait rounds up to a multiple of `SpawnLogicRate`. With `SpawnLogicRate=10`, a `SpawnSpawnRate` of `25` launches one aircraft every 30 frames. With `0`, every aircraft that is ready launches at the same decision. A negative value counts as `0`.
