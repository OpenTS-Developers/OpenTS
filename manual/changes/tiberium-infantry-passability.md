---
title: Infantry can walk on the large Tiberium crystals if their land type allows it
category: fix
release: 0.1.0
targets:
- type: system
  id: movement-and-terrain
  effect: changed
credit: [ZivDero, AlexB]
---

Whether infantry can walk on Tiberium now depends only on the `Foot` percentage of the cell's [land type](/systems/terrain/). Before, the overlays `BTIB01` to `BTIB12` were always impassable for infantry.
