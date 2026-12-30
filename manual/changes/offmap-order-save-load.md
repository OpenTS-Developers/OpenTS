---
title: Fix saves that couldn't be loaded because of an aircraft's order
category: fix
release: 0.3.0
targets: []
credit:
- ZivDero
---

This happened if the game was saved while an aircraft had an order to move to or attack a place outside the map. Now the save can be loaded, and the aircraft drops the order, as it would have done without loading.
