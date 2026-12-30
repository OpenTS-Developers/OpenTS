---
title: Fix parts of the map showing an old picture when a lot changes at once
category: fix
release: 0.1.0
targets: []
credit:
- ZivDero
---

If more than 800 cells changed in one frame, the game didn't redraw the cells after the first 800 until they changed again or the whole screen was redrawn. Now it redraws all of them.
