---
title: Finished units wait when they can't leave the factory, instead of being refunded
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

If a player's finished vehicle or infantry unit can't leave its factory yet, and no other factory can let it out, it now waits and comes out as soon as it can. This happens when a war factory or barracks is still letting out the previous unit, or when units stand on all cells next to the factory that the new one could use. Before, the unit was canceled and refunded.

The AI now also keeps a finished unit when all cells next to the factory are occupied, and tries again later.
