---
title: Add replays of skirmish and multiplayer matches
category: feature
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit: [ZivDero]
---

The game now records every new skirmish and multiplayer match that is started with [`spawn.ini`](/formats/spawn-ini/#replays) or a [launch request](/formats/launch-request/#recording). The replays are in the folder `Replays`, and the game never deletes them. Missions and loaded games aren't recorded.

To turn this off, a client can set `EnableReplayRecording=no` in `spawn.ini` or `recording.enabled` to `false` in the launch request. A launch request can also set the file and decide whether it contains the map, and its result has the path of the replay.
