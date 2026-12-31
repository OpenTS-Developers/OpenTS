---
title: Add replays of skirmish and multiplayer matches
category: feature
release: 0.3.0
targets:
- type: command
  id: launch:replay
  effect: added
- type: command
  id: launch:verify-replay
  effect: added
- type: command
  id: ReplayPause
  effect: added
- type: command
  id: ReplayStep
  effect: added
- type: command
  id: ReplayBar
  effect: added
- type: command
  id: IncreaseGameSpeed
  effect: changed
- type: command
  id: DecreaseGameSpeed
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
credit: [ZivDero]
---

The game now records every new skirmish and multiplayer match that is started with [`spawn.ini`](/formats/spawn-ini/#replays) or a [launch request](/formats/launch-request/#recording). The replays are in the folder `Replays`, and the game never deletes them. Missions and loaded games aren't recorded.

To turn this off, a client can set `EnableReplayRecording=no` in `spawn.ini` or `recording.enabled` to `false` in the launch request. A launch request can also set the file and decide whether it contains the map, and its result has the path of the replay.

At the end of the file, a replay has the [statistics](/formats/launch-request/#statistics) of all houses for other programs.

[`-REPLAY=<file>`](/using/command-line/#replay) plays a [replay](/systems/replays/). It shows what the player who recorded it could see. You can scroll and select one unit at a time, but not give orders. The bar at the bottom of the map pauses the replay and changes its speed, from half the speed of the match to as fast as the computer can. Clients can also use a [launch request](/formats/launch-request/#replay) or `ReplayFile` in `spawn.ini`.

[`-VERIFYREPLAY=<file>`](/using/command-line/#verify-replay) plays a replay without a window and compares every frame with the recording. The exit code is `0` if everything is the same, so a script can test whether a change to the game or a mod affects old replays. With a [launch request](/formats/launch-request/#verify), the result file also says what is different and in which frame.
