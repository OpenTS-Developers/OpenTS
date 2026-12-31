---
title: Allow maps to give players a radar that also works with low power
category: feature
release: 0.3.0
breaking: true
targets:
- type: key
  id: FreeRadarOnLowPower
  effect: added
- type: key
  id: FreeRadar
  effect: changed
- type: system
  id: power
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
---

With [`FreeRadarOnLowPower=yes`](/keys/freeradaronlowpower/) in the `[Basic]` section of a map that also has [`FreeRadar=yes`](/keys/freeradar/), the player's radar no longer goes off with low power. Ion storms still turn it off. Without `FreeRadar=yes`, the setting has no effect.
