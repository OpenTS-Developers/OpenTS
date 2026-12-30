---
title: Add sounds for transports when passengers enter or get out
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

[`EnterTransportSound`](/keys/entertransportsound/) sets the sound that a transport plays for each passenger that enters, and [`LeaveTransportSound`](/keys/leavetransportsound/) the one for each passenger that gets out when it unloads.

CCHyper and tomsons26 wrote the Vinifera feature that this is based on.
