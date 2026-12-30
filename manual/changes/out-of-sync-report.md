---
title: Out-of-sync reports show whose game was different, and are in the Debug folder
category: feature
release: 0.2.0
targets:
- type: system
  id: developer-mode
  effect: changed
- type: command
  id: launch:desync-test
  effect: added
credit:
- ZivDero
- Rampastring
- dkeeton
---

When a match goes out of sync, the [report](/using/out-of-sync-reports/) is now written to the folder `Debug` next to the program. Its name contains the house of the local player, the date and time, and the frame. Before, it was `SYNC<n>.TXT` in the working directory. Each computer writes at most one report per frame and three per match, and this no longer changes the random numbers of the match.

The report has new contents:

- all players whose checksum was different, with the checksums of both computers
- the session identity and the seed, which show whether two reports are from the same match
- IDs of units and buildings. Each has the same ID on all computers that are still in sync
- lists of the last random numbers, targets, mission orders, facings, animations and events. Their length is limited, and the newest entries come first

All computers now compare their checksums before they execute the events of a frame, so the reports of two players show the same moment.

To test the reports, use the new option [`-DESYNCTEST=<frame>`](/using/command-line/#desync-test). It makes the checksum of this computer wrong once, at this frame or soon after it.

If a recording goes out of sync while it is played back, the message is now "The game is out of sync." instead of "Reconnection Error!".

Rampastring wrote the state histories of ts-patches and the check in Vinifera that compares checksums before the events. dkeeton wrote the extended sync file of ts-patches, from which the FPU control word in the report comes.
