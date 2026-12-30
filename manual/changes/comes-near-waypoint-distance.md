---
title: Add a setting for the distance of the event Comes near waypoint
category: feature
release: 0.3.0
targets:
- type: key
  id: ComesNearWaypointDistance
  effect: added
- type: event
  id: TEVENT_NEAR_WAYPOINT
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- Rampastring
---

[`ComesNearWaypointDistance`](/keys/comesnearwaypointdistance/) in `[General]` of `rules.ini` sets how close a unit has to get to the waypoint for the trigger event [Comes near waypoint](/mapping/events/tevent-near-waypoint/), in leptons.

Rampastring wrote the original version for Vinifera.
