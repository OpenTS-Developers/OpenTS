---
title: Fix the radar tracking units that aren't on the map
category: fix
release: 0.1.0
targets:
- type: system
  id: map-visibility
  effect: changed
credit: [ZivDero, AlexB]
---

Units and buildings that aren't on the map, such as passengers in a transport, can no longer be added to the radar. If one is still tracked by mistake, it is now removed before it is deleted.
