---
title: Ships in reinforcements now arrive on water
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

Vehicles with [`MovementZone=Water` or `WaterBeach`](/keys/movementzone/) are no longer put into a transport when they come as [reinforcements](/mapping/actions/taction-reinforcements/). They come from the edge of the map on water, or appear near the waypoint on a cell that they can be on, separately from the rest of their team. All ships of a team enter the map in the same place. If some of them have `Water`, this is a cell that they can enter, if there is one.

If one of the transports in the team is a ship, the passengers arrive in this ship.
