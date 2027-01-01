---
title: Fix finished units needing a click after their factory is switched on again
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: system
  id: sidebar
  effect: changed
credit:
- ZivDero
---

If all factories for a finished unit are switched off, the unit waits. It now comes out as soon as the player switches one of them on again. Before, the player also had to click its cameo.
