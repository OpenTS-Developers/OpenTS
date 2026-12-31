---
title: Add launch requests, a new way for launchers to start a game
category: feature
release: 0.3.0
targets:
- type: command
  id: launch:launch
  effect: added
- type: format
  id: launch-request
  effect: added
credit:
- ZivDero
---

With a [launch request](/formats/launch-request/), a file that is passed with `-LAUNCH=<file>`, a launcher can start a mission, a skirmish, a multiplayer match, a saved game or a map picture. If the request sets a result file, the game writes there whether it accepted the request, why it rejected it, how each mission or match ended, and, after a crash, where the crash report is. The file also has [statistics](/formats/launch-request/#statistics) of all houses, such as what each of them built, destroyed and lost.

In [out-of-sync reports](/using/out-of-sync-reports/), the line `Session identity:` is now a checksum of the description of the launched game. This applies to games started with `spawn.ini` or a launch request. For the same `spawn.ini`, the value is different from the one in earlier versions. When a saved game is resumed with `spawn.ini`, the line no longer has a checksum.
