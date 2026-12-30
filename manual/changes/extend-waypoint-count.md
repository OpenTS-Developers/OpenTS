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
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- ZivDero
- CCHyper
---

A map can now place waypoints numbered `0` to `32766`; the limit used to be `100`. `[Waypoints]`, [`HomeCell`](/keys/homecell/) and [`AltHomeCell`](/keys/althomecell/) in `[Basic]`, the waypoint labels in trigger actions and TeamTypes, and the waypoint numbers in trigger actions all accept the wider range. The last label is `AVLG`.

An `AltHomeCell` that the map doesn't place, or that is outside `0` to `32766`, now opens the view in the middle of the map. It used to open at cell `0,0`.

A waypoint label is now read in full: `AAA` names waypoint `702` instead of `AA` (`26`), and a label with a character other than a letter names no waypoint instead of keeping up to its first two letters.

A [`Waypoint`](/keys/waypoint/) that names a waypoint the map doesn't place can now crash the game when it uses that team. Before, a team with an unplaced waypoint had no origin in Release builds.

[Play Sound Effect (Random)...](/mapping/actions/taction-play-sound-random/) now chooses from all waypoints on the map. It used to stop at the first 100.

Credits to ZivDero and CCHyper for their original Vinifera implementation for this feature.
