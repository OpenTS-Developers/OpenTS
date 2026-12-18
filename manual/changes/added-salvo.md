---
title: Configure aircraft salvos and restore CurleyShuffle=no firing
category: feature
release: 0.3.0
targets:
- type: key
  id: Salvo
  effect: added
- type: key
  id: CurleyShuffle
  effect: changed
credit:
- JoyfulShush
---

Aircraft types can set `Salvo` in their `rules.ini` sections to choose how many shots they fire from each ammo charge. Positive values override the default count, and zero or negative values keep it.

A non-strafing aircraft with `CurleyShuffle=no` now spends one ammo charge for each configured salvo while it stays at the firing position. Previously, it never spent ammunition there and could keep firing indefinitely while the target remained in range and no new order replaced the attack.
