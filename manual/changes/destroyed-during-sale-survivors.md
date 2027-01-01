---
title: Fix extra survivors when a building is destroyed while it is being sold
category: fix
release: 0.3.0
targets:
- type: system
  id: destruction-and-debris
  effect: changed
credit:
- JoyfulShush
---

The destroyed building could release more [survivors](/systems/destruction-and-debris/#building-survivors), in addition to those from the sale. Destroying the building now releases no additional survivors.
