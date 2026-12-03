---
title: Extend scenario waypoint numbering to 32766
category: feature
release: 0.3.0
targets:
- type: key
  id: Waypoint
  effect: changed
- type: key
  id: HomeCell
  effect: changed
- type: key
  id: AltHomeCell
  effect: changed
- type: format
  id: scenario-waypoints
  effect: changed
credit:
- JoyfulShush
- ZivDero
- CCHyper
---

A scenario can now place waypoints numbered `0` through `32766`; the waypoint table used to end at `100`. The `[Waypoints]` section now reads entries with those numbers. The `HomeCell=` and `AltHomeCell=` settings in `[Basic]`, which name the waypoint a mission opens its view on, and the waypoint labels in trigger actions and TeamTypes all accept the wider range. The last label is `AVLG`.

A label is now read in full: `AAA` names waypoint `702` where it used to name `AA` at `26`, and a label containing a character other than a letter names no waypoint where it used to keep up to its first two letters.

Credits to ZivDero and CCHyper for their original Vinifera implementation for this feature.
