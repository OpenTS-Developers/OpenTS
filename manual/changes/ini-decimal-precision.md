---
title: Read decimal numbers and percentages without losing a point or a frame
category: fix
release: 0.3.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit: [ZivDero]
---

Decimal numbers and percentages in INI files are now read at full precision. The game used to read many of them slightly low, and a result that was then rounded down could lose a whole point or frame.

With the retail rules, a `C4Delay=.03` charge now detonates after 27 frames instead of 26, and a `CloakDelay=.02` wait lasts 18 frames instead of 17.
