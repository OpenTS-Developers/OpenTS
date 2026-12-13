---
title: Load games saved with an aircraft ordered off the map
category: fix
release: 0.3.0
targets: []
credit:
- ZivDero
---

A game saved while an aircraft held an order to move to or attack a location outside the map could not be loaded. Such a save now loads, and the aircraft drops that order on its next frame, as it would have without the save.
