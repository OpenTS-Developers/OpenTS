---
title: Fix memory errors with more than 20 rows of cameos at high resolutions
category: fix
release: 0.1.0
targets:
- type: system
  id: sidebar
  effect: changed
credit: [ZivDero]
---

The sidebar can now show up to 60 rows of cameos. Before, a resolution with room for more than 20 overwrote other memory. If there is room for more than 60, the background of the sidebar ends below the last row.
