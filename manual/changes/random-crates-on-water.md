---
title: Fix missing random crates on maps with water
category: fix
release: 0.3.0
targets:
- type: system
  id: crates
  effect: changed
- type: key
  id: WoodCrateImg
  effect: changed
credit:
- ZivDero
---

If the place for a [random crate](/systems/crates/#random-crates) is on water and `WaterCrateImg` isn't set, a crate with the normal `WoodCrateImg` now appears nearby on land, on a free cell that tracked vehicles can reach. If there is none, there is still one crate fewer for a while. Before, it didn't appear, and there was one crate fewer until its time had passed and the next one was placed.
