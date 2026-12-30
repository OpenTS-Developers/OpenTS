---
title: Fix cameos that appear and disappear again and again
category: fix
release: 0.2.0
targets:
- type: system
  id: sidebar
  effect: changed
credit: [ZivDero]
---

If a player met all conditions for a unit or building but had no factory that could build it, its cameo kept appearing and disappearing, and EVA announced new construction options each time. This happened, for example, if the [`Owner`](/systems/production/#owners) of a unit had no country in common with the factory. Now such a cameo doesn't appear.
