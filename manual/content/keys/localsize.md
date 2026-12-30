---
key: LocalSize
summary: The part of the map that players can see and use, in cells.
section: mission-settings#map-area
see_also: [Size]
when_omitted:
  kind: value
  value: "the whole playfield, trimmed like a written value"
---

If it is too large, the game makes it smaller. For a map with `Size=0,0,width,height`, these are the limits:

```text
X, Y   at least 2
width  at most width of the map - X - 2
height at most height of the map - Y - 6
```

Units can be placed outside, for example to come in later. Once infantry or a vehicle has been inside, it can't leave again. The exceptions are trains, units on the `Retreat` [mission](/reference/enums/mission/), and teams whose script moves them to a waypoint outside. Units that leave this way are normally removed from the game. Aircraft can leave the area at any time, but they are only removed there if they came as reinforcements or belong to a team that leaves the map.

The trigger action [Resize Player View...](/mapping/actions/taction-resize-player-view/) changes the area during a mission, with the same limits.
