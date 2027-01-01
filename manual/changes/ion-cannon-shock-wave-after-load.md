---
title: Fix the shock wave of an ion cannon ending when a save is loaded
category: fix
release: 0.3.0
targets:
- type: system
  id: superweapons
  effect: changed
credit:
- EJ
---

If the game was saved while the shock wave of an [ion cannon](/systems/superweapons/#ion-cannon) was still spreading, it was gone after loading. Now it continues.
