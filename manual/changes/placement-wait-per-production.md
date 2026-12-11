---
title: Drop a canceled production's placement wait
category: fix
release: 0.3.0
targets:
- type: key
  id: PlacementDelay
  effect: changed
credit:
- ZivDero
---

When a computer house cancels a production whose finished object is waiting [`PlacementDelay`](/keys/placementdelay/) minutes to leave, the next production at that factory no longer inherits the remaining wait. Before, a structure kept the remaining wait for its next vehicle, infantryman, aircraft or structure, so that object could not leave until the wait ran out. Naval vehicles, defenses and slots that [`AISharedQueues`](/keys/aisharedqueues/) lists already started without it.
