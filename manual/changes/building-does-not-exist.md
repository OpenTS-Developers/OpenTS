---
title: Add a trigger event for a building that doesn't exist
category: feature
release: 0.3.0
targets:
- type: event
  id: TEVENT_BUILDING_DOES_NOT_EXIST
  effect: added
credit:
- ZivDero
---

The event [Building does not exist](/mapping/events/tevent-building-does-not-exist/) (`80`) is true while the house of the trigger has no building of this type on the map. Buildings that are still being produced don't count, and neither do walls and upgrades.
