---
title: Fix a gate not being sold if a unit drives up to it
category: fix
release: 0.3.0
targets:
- type: key
  id: Gate
  effect: changed
credit:
- ZivDero
---

If a unit wanted to pass a [gate](/systems/walls-and-gates/#gates) while it was being sold, the gate opened and the sale was canceled. Now the sale continues.
