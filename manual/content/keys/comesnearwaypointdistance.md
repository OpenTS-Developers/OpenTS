---
key: ComesNearWaypointDistance
summary: How close a unit has to get to a waypoint for the trigger event Comes near waypoint, in leptons.
section: trigger-springing#distance-to-waypoints
when_omitted:
  kind: value
  value: "1280"
  note: Five cells.
---

Don't enter cells here: `5` is only 5 leptons, not 5 cells.

The distance is measured to the middle of the cell with the waypoint. With `128`, the unit has to enter this cell. Don't go below `100`, because infantry doesn't stand in the middle of a cell and may never get close enough.
