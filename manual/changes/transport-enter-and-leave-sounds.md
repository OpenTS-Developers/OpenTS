---
title: Let a transport play sounds as passengers board and get out
category: feature
release: 0.3.0
targets:
- type: key
  id: EnterTransportSound
  effect: added
- type: key
  id: LeaveTransportSound
  effect: added
- type: system
  id: transports
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, CCHyper, tomsons26]
---

`EnterTransportSound=` in a transport's section of `rules.ini` sets the sound the transport plays at its position each time an infantry or vehicle passenger boards it.

`LeaveTransportSound=` in the same section sets the sound it plays each time a passenger gets out onto the map while the transport unloads.

CCHyper and tomsons26 are credited for the original Vinifera implementation.
