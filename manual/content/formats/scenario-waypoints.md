---
format_id: scenario-waypoints
title: Scenario waypoints
summary: Places a scenario's numbered waypoints in its map file's `[Waypoints]` section.
kind: file
filenames:
- "<scenario>.INI"
- "*.MAP"
- "*.MPR"
source_files:
- code/scenario.cpp
- code/mapwpt.cpp
- code/mapwpt.hh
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

A map file places its scenario waypoints in `[Waypoints]`. Each entry names a waypoint by its number and gives the cell the waypoint marks. The game reads the section as the scenario loads, before it creates the scenario's objects.

The entry name is the waypoint number, from `0` through `32766`, written in decimal. The value is the cell, written as `Y × 1000 + X`, where `X` is the column and `Y` the row. A column is below `1000`, so each cell has one value. For example, cell `5,10` is written `10005`.

```ini title="map file"
[Waypoints]
0=50050      ; cell 50,50, the first start position
98=25075     ; cell 75,25, the home waypoint by default
```

A waypoint the section does not list is unplaced. A value of `0` is also unplaced, so the section cannot place a waypoint on cell `0,0`. The engine looks up entries by their decimal names `0` through `32766`, so any other entry name is ignored.

Spawn houses name waypoints `0` through `7` as the start positions; [Scenario object records](/formats/scenario-objects/) describes them. The engine sets aside `98` as the default home waypoint, `99` as the reinforcement waypoint, and `100` for a special airdrop waypoint. [`HomeCell`](/keys/homecell/) and [`AltHomeCell`](/keys/althomecell/) choose which waypoint a mission's view opens on.

TeamType `Waypoint=` values and the trigger actions that read a waypoint label name these waypoints by letter. [`Waypoint`](/keys/waypoint/) gives the mapping to numbers.
