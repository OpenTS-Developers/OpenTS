---
title: Keep a finished vehicle out of a war factory that is still being built
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A finished vehicle or infantryman no longer leaves through a factory that is still in its buildup. It leaves through another of the house's factories that can build it, or waits until the buildup ends. Before, a vehicle whose first choice was a war factory in its buildup appeared inside it, and the end of the buildup canceled the factory's unloading, so the vehicle could stay inside.
