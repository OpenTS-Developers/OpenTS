---
title: The time before a lost packet is sent again depends on the connection
category: performance
release: 0.2.0
targets:
- type: system
  id: network-transport-timing
  effect: added
credit:
- ZivDero
---

In multiplayer, a packet that the other player didn't confirm used to be sent again at a fixed interval. Now the game measures the round trip to each player, and calculates from it when to [repeat a packet](/systems/network-transport-timing/#repeats) and when the connection times out. The wait doubles with each repeat of the same packet, up to a limit. If the latency gets higher than the time before a repeat, this time doubles too, up to 4 seconds, so that the connection can still be measured.

Lobby messages, chat and other messages that don't belong to the frames of the match are still repeated at a fixed interval.
