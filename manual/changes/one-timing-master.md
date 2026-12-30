---
title: Fix matches that stalled or went out of sync because of the player who loaded slowest
category: fix
release: 0.3.0
targets:
- type: system
  id: network-synchronization
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
---

In a match started by a client, a computer that finished loading after the host could choose another player to [control the network timing](/systems/network-synchronization/#the-master) than the others did. The timing was then never adjusted, or only for some players. Now every computer chooses the player with the lowest house number. The host no longer needs the lowest `Color` in `spawn.ini`.
