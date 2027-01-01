---
title: Fix rounding errors in decimal numbers and percentages
category: fix
release: 0.3.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit: [ZivDero]
---

The game read many decimal numbers and percentages in INI files slightly too low. If the result was then rounded down, it could be a whole point or frame too low. With `C4Delay=.03`, for example, a charge exploded after 26 frames instead of 27, and with `CloakDelay=.02`, the wait was 17 frames instead of 18.
