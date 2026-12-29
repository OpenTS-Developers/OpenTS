---
title: Fix the radar going off when only one of several radar buildings is disabled
category: fix
release: 0.3.0
targets:
- type: key
  id: Radar
  effect: changed
- type: system
  id: power
  effect: changed
credit:
- JoyfulShush
---

If a player had several buildings with [`Radar=yes`](/keys/radar/) and one of them was disabled by an EMP, the radar could go off although another one still worked. Now one working radar building is enough.
