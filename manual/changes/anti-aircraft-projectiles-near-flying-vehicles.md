---
title: Fix anti-aircraft projectiles often missing flying vehicles
category: fix
release: 0.3.0
targets:
- type: key
  id: AA
  effect: changed
credit:
- ZivDero
---

A projectile with [`AA=yes`](/keys/aa/) explodes when it is close to an aircraft or jumpjet in the air, even if it would miss. Now this works for flying vehicles too.

These projectiles exploded too early next to a jumpjet that was just taking off or landing, and did less damage. Now they do full damage.
