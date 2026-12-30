---
title: Multiplayer matches adapt to the slowest connection while they run
category: performance
release: 0.2.0
targets:
- type: system
  id: network-synchronization
  effect: added
credit:
- ZivDero
---

During a multiplayer match, the game now adjusts how often each computer sends its commands and how many frames later they are carried out. At the start of a match, each computer sends commands every two frames, and the game carries them out six frames later. After that, the timing depends on the player with the slowest computer and on the slowest connection between any two players.

If a connection gets worse, the game changes to a slower [timing](/systems/network-synchronization/#timing) the next time it checks. During the match, it only starts to get faster after several checks in a row have found that this is possible, and only while no player has recently waited 0.1 seconds or longer for the others. The players see a message when the target for the connection quality changes.

Internet games used to lengthen every frame by up to 30 milliseconds while a player's latency was high compared with the delay of the commands. They don't do that anymore.

All players need the same version of OpenTS, because every computer now sends the new event `NETWORK_REPORT`. Recordings contain it too, so play a recording with the version that wrote it. The other events have the same IDs as before, but `LATENCYFUDGE` and `PROCESS_TIME` are no longer sent.
