---
title: LAN games use UDP instead of IPX
category: feature
release: 0.1.0
breaking: true
migration:
- Allow UDP port 1234 between the players, who have to be in the same local network. The settings for IPX no longer have any effect.
targets:
- type: key
  id: Socket
  effect: removed
- type: key
  id: NetCard
  effect: removed
- type: key
  id: DestNet
  effect: removed
- type: command
  id: launch:destination-network
  effect: removed
- type: command
  id: launch:socket
  effect: removed
credit: [ZivDero, tomsons26]
---

LAN games are now found with a broadcast in each network that the computer is connected to. The settings `Socket`, `NetCard` and `DestNet` and the launch options `-SOCKET` and `-DESTNET` are removed. A computer can only host one LAN game at a time.
