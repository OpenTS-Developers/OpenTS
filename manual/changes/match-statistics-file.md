---
title: Add a statistics file of each match for ladders
category: feature
release: 0.2.0
targets:
- type: format
  id: stats-dmp
  effect: added
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
- FunkyFr3sh
- Iran
- dkeeton
---

With `WriteStatistics=yes` in `spawn.ini`, the game writes the file [`stats.dmp`](/formats/stats-dmp/) when a multiplayer match is decided, but not on the computer of an observer. The CnCNet quick match client can upload it to the ladder. The file contains the name, result, country, color, starting position and unit counts of each human player, the number of the match from `GameID`, and the map from `UIMapName` and `MapHash`. If the match continues from a saved game, the counts and the length include the part before it.

FunkyFr3sh, Iran and dkeeton wrote the statistics file of ts-patches that this is based on.
