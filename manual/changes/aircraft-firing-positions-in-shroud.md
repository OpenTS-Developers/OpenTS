---
title: Fix aircraft not attacking targets surrounded by shroud
category: fix
release: 0.3.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit:
- Rampastring
---

In a campaign, a [hovering](/systems/aircraft-operations/#hovering) aircraft could get stuck in the air when its target was surrounded by shroud, because it wasn't allowed to fire from a cell under the shroud. Now it is.
