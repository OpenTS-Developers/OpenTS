---
title: Bring reinforcement ships in by water
category: feature
release: 0.3.0
targets:
- type: action
  id: TACTION_REINFORCEMENTS
  effect: changed
- type: action
  id: TACTION_REINFORCEMENTS_SPECIAL
  effect: changed
credit:
- ZivDero
---

A reinforcement ship, a vehicle whose `MovementZone` is `Water` or `WaterBeach`, is no longer loaded into a transport. It enters at a map edge cell on water, or appears on water near the waypoint, apart from the rest of its group. All the ships of a group use one entry cell, which a `Water` ship in the group can enter when there is one. When the group's transports include a ship, that ship carries the passengers. Groups without ships arrive as before.
