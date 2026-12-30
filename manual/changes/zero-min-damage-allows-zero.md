---
title: Fix attacks always doing at least 1 point of damage, even with MinDamage=0
category: fix
release: 0.2.0
targets:
- type: key
  id: MinDamage
  effect: changed
- type: key
  id: Verses
  effect: changed
credit: [ZivDero]
---

With `0%`, or another percentage that leaves less than 1 point of damage, in [`Verses`](/keys/verses/), targets near the explosion still took 1 point of damage, even with [`MinDamage=0`](/keys/mindamage/). Now they take none if `MinDamage` is `0` or less. With a positive `MinDamage`, the damage is the same as before.
