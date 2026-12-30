---
title: Fix a crash with fewer than five values in Verses
category: fix
release: 0.2.0
targets:
- type: key
  id: Verses
  effect: changed
credit: [ZivDero]
---

A [`Verses`](/keys/verses/) list with one to four values crashed the game while it loaded the rules. Now it only changes the percentages of the first armor types in the order, and the others keep their earlier ones.
