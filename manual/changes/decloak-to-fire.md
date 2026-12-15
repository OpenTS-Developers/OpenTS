---
title: Let weapons fire without uncloaking
category: feature
release: 0.3.0
targets:
- type: key
  id: DecloakToFire
  effect: added
credit:
- ZivDero
---

A weapon section in `rules.ini` can now set `DecloakToFire=no`. Its owner then fires it while hidden or fading, and firing it neither ends the cloak nor restarts the cloak delay.
