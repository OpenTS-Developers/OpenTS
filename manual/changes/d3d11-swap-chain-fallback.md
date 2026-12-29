---
title: Fix Direct3D 11 not starting on Windows 7
category: fix
release: 0.3.0
targets:
- type: key
  id: Renderer
  effect: changed
credit:
- ZivDero
- jampai
---

If the game can't initialize Direct3D 11 on the first attempt, it now tries again with a scaling mode that Windows 7 supports. This can make [Direct3D 11](/keys/renderer/) work on Windows 7 with the Platform Update.
