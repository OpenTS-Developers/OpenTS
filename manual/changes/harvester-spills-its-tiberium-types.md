---
title: Fix destroyed harvesters always leaving green Tiberium
category: fix
release: 0.3.0
targets:
- type: system
  id: harvesting
  effect: changed
- type: system
  id: tiberium
  effect: changed
credit:
- ZivDero
---

When a harvester explodes, the Tiberium that it leaves on the ground is now of the types that it carried, in about the same proportions. Before, it was always the first type in `[Tiberiums]`.
