---
key: WaypointAnimationSpeed
summary: Time between two frames of the animated markers on waypoint paths, in ticks of 16 milliseconds.
section: waypoint-paths#waypoint-paths
see_also: [MaxWaypointPathLength]
when_omitted:
  kind: value
  value: "12"
---

A higher value makes the animation slower, despite the name of the key. The ticks are real time, so the game speed normally doesn't change it. The animation shows at most one new frame per game frame, so very low values all look the same.

The markers are frames 191 to 200 of `MOUSE.SHP`.
