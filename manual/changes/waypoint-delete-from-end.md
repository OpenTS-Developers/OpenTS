---
title: Delete Waypoint now works without picking up a waypoint first
category: feature
release: 0.2.0
targets:
- type: command
  id: DeleteWaypoint
  effect: changed
credit: [ZivDero, dkeeton]
---

The [Delete Waypoint](/commands/deletewaypoint/) hotkey only worked on a waypoint that the player had picked up. Without one, it now removes the last waypoint of the selected [path](/systems/waypoint-paths/#changing-a-path), so players can press it several times to delete the path from its end.

A [loop](/systems/waypoint-paths/#loops) now remains a loop when any waypoint except the last is deleted. Before, deleting any of them opened it. If the waypoint to which the loop returns is deleted, the loop returns to the next waypoint instead. Deleting the last waypoint still opens the loop.

dkeeton is credited for the ts-patches change that the first part follows.
