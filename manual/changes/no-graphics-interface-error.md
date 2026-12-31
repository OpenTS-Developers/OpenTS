---
title: Fix the game running in a blank window when no graphics interface works
category: fix
release: 0.3.0
targets:
- type: key
  id: Renderer
  effect: changed
credit:
- ZivDero
---

Now the game shows an error and closes. [`Renderer`](/keys/renderer/) sets which graphics interface it uses.
