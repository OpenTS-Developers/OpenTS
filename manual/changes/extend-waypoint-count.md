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
- type: action
  id: TACTION_PLAY_SOUND_RANDOM
  effect: changed
credit:
- JoyfulShush
- ZivDero
- CCHyper
---

A scenario can now place waypoints numbered `0` through `32766`; the waypoint table used to end at `100`. The `[Waypoints]` section reads entries with those numbers. The `HomeCell=` and `AltHomeCell=` settings in the map file's `[Basic]` section, the waypoint labels in trigger actions and TeamTypes, and the waypoint numbers a trigger action line can give all accept the wider range. The last label is `AVLG`.

A label is now read in full: `AAA` names waypoint `702` where it used to name `AA` at `26`, and a label containing a character other than a letter names no waypoint where it used to keep up to its first two letters.

An `AltHomeCell` or `Waypoint=` value that names a waypoint the map does not place now stops the game when the engine looks the waypoint up, as does a `HomeCell` or `AltHomeCell` number outside `0` through `32766`: a Release build crashes and a Debug build stops at a failed assertion. A team whose origin was unplaced used to have no origin, and an unplaced alternate used to open the view at cell `0,0`.

Play Sound Effect (Random) now chooses among every waypoint the scenario places; it used to stop at the first 100.

Credits to ZivDero and CCHyper for their original Vinifera implementation for this feature.
