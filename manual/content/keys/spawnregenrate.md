---
key: SpawnRegenRate
summary: How many game frames an aircraft spawner takes to replace a lost aircraft.
see_also: ["SpawnReloadRate", "SpawnsNumber", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "0"
---

When an aircraft of an [aircraft spawner](/systems/aircraft-spawners/) is destroyed, its replacement appears aboard this many frames later. Each lost aircraft has its own delay, so several can be replaced at once.

The replacement appears at the first [decision](/keys/spawnlogicrate/) after the delay ends. A negative value counts as `0`.
