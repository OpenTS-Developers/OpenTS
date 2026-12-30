---
title: Fix wrong loss counts on maps with more than 20 houses
category: fix
release: 0.3.0
targets:
- type: event
  id: TEVENT_NUNITS_DESTROYED
  effect: changed
- type: event
  id: TEVENT_NBUILDINGS_DESTROYED
  effect: changed
credit:
- ZivDero
---

If a house destroyed or captured something that belonged to a house after the first 20, the loss could be added to the count of the house that destroyed or captured it. The trigger events [Destroyed, Units, #...](/mapping/events/tevent-nunits-destroyed/) and [Destroyed, Buildings, #...](/mapping/events/tevent-nbuildings-destroyed/) use this count. Other values of the same house could be overwritten too, such as the center of its base. Now these losses are counted like all others.
