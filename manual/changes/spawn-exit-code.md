---
title: Fix exit code 0 after a failed start with SPAWN.INI
category: fix
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit: [ZivDero]
---

The game used to exit with the code `0` even if it rejected `spawn.ini` or couldn't open the network or load the saved game. Now the code is `1`. It is also `1` when a match ends before the first frame because the players have loaded different games. A client can use it to see if the match was played.
