---
format_id: scenario-waypoints
title: Scenario waypoints
summary: Places a map's numbered waypoints in the [Waypoints] section.
kind: file
filenames:
- "<scenario>.INI"
- "*.MAP"
- "*.MPR"
source_files:
- code/coord.h
- code/scenario.cpp
- code/waypoint.hh
related:
- type: format
  id: ini-syntax
- type: format
  id: scenario-objects
- type: key
  id: HomeCell
- type: key
  id: AltHomeCell
- type: key
  id: Waypoint
---

A map file places its waypoints in `[Waypoints]`. Each entry gives a waypoint number and the cell that it marks. The game reads the section when it loads the map, before it creates teams and objects.

The entry name is the waypoint number, from `0` to `32766`, in decimal. The value is the cell, written as `Y × 1000 + X`, where `X` is the column and `Y` is the row. A column is below `1000`, so each cell has one value. For example, cell `5,10` is `10005`.

```ini title="map file"
[Waypoints]
0=50050      ; cell 50,50, the first starting position
98=25075     ; cell 75,25, the default home waypoint
```

A waypoint that isn't listed is unplaced. A value of `0` is also unplaced, so this section can't place a waypoint on cell `0,0`. Any other entry name, including numbers outside `0` to `32766` or with leading zeros, is ignored.

Waypoints `0` to `7` are the starting positions for [spawn houses](/formats/scenario-objects/#spawn-houses). [Mission settings](/systems/mission-settings/#waypoints) lists the other reserved numbers, and [`HomeCell`](/keys/homecell/) and [`AltHomeCell`](/keys/althomecell/) set which waypoint a mission's view opens on.

The [`Waypoint`](/keys/waypoint/) of a TeamType and trigger actions that read a waypoint label use [letters](/formats/scenario-triggers/#waypoints) instead of numbers.
