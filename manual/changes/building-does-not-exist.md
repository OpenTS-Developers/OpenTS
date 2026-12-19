---
title: Add the Building does not exist trigger event
category: feature
release: 0.3.0
targets:
- type: event
  id: TEVENT_BUILDING_DOES_NOT_EXIST
  effect: added
credit:
- ZivDero
---

Event 80 is satisfied while the trigger's house has no separate building of the specified type on the map. Buildings in production, wall overlays and installed upgrades do not count.
