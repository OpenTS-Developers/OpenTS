---
key: MaxWaypointPathLength
summary: Maximum number of waypoints in each waypoint path of a player.
section: waypoint-paths#waypoint-paths
when_omitted:
  kind: value
  value: "15"
---

Don't set it above `128`, or the game can crash when units are sent along a longer path. With `0` or a negative number, players can't place any waypoints.

A path with the maximum number of waypoints can't be [looped](/systems/waypoint-paths/#loops), so a loop always has at least one fewer.
