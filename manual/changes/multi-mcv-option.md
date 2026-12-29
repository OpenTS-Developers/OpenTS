---
title: Add MultiMCV to lift the country limit of captured Construction Yards
category: feature
release: 0.2.0
targets:
- type: key
  id: MultiMCV
  effect: added
- type: system
  id: production
  effect: changed
credit: [ZivDero]
---

Normally, a Construction Yard only builds what the country of the player who built it (or its MCV) can own, even after it has been captured. With [`MultiMCV=yes`](/keys/multimcv/), only the [owners](/systems/production/#owners) of the Construction Yard and of the building matter.

The setting works as in Vinifera, so rules for Vinifera don't have to be changed.
