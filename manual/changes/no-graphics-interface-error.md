---
title: Close with an error when no graphics interface starts
category: fix
release: 0.3.0
targets:
- type: key
  id: Renderer
  effect: changed
credit:
- ZivDero
---

When no graphics interface starts, the game now shows an error and closes. Before, it kept running in a blank window.
