---
title: Fix some Verses percentages doing one point of damage too little
category: fix
release: 0.3.0
targets:
- type: key
  id: Verses
  effect: changed
credit: [ZivDero]
---

With some percentages in [`Verses`](/keys/verses/), a hit did one point less damage than in Tiberian Sun. For example, a warhead with `35%` against `heavy` did 6 points of damage instead of 7 with a hit of 20.
