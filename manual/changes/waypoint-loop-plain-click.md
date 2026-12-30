---
title: Waypoint paths can now be looped with a normal click, without Shift
category: feature
release: 0.2.0
targets:
- type: command
  id: WaypointMode
  effect: changed
- type: system
  id: waypoint-paths
  effect: added
credit: [ZivDero, dkeeton]
---

In waypoint mode, a click on an earlier waypoint of the selected path now makes a [loop](/systems/waypoint-paths/#loops), if the path isn't one already and doesn't have the maximum number of waypoints. Before, this needed Shift.

To [move such a waypoint](/systems/waypoint-paths/#changing-a-path), the player now holds Shift and clicks on it. A normal click still picks up a waypoint if it is the last one of the selected path, belongs to another path, or is on a path that is a loop or has the maximum length.

dkeeton is credited for the change in ts-patches, which this one is based on.
