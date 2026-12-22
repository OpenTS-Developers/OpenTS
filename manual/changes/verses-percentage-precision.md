---
title: Stop Verses percentages from losing a point of damage
category: fix
release: 0.3.0
targets:
- type: key
  id: Verses
  effect: changed
credit: [ZivDero]
---

Some `Verses=` percentages dealt one point less damage than Tiberian Sun did. A warhead with `35%` against `heavy` armor, for example, dealt 6 points from a 20-point hit. It now deals 7.
