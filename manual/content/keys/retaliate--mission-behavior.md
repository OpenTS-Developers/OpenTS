---
key: Retaliate
scope: mission-behavior
label: Missions
summary: Allows units and buildings on this mission to attack enemies that damage them.
section: target-selection#unit-missions
when_omitted:
  kind: value
  value: "yes"
---

By default, the player's units only return fire on `Guard`, `Area Guard` and `Patrol`. For other missions, you also need [`PlayerReturnFire=yes`](/keys/playerreturnfire/).

With `no`, damaged buildings can still return fire if they belong to the AI, or if you set `PlayerReturnFire=yes`. This doesn't apply to buildings whose primary weapon can hit targets in the air.
