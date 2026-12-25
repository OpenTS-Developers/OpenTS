---
title: Move random crates drawn on water to land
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

A random crate placed on a water cell while `WaterCrateImg` is unset now appears on a nearby free cell that tracked vehicles can cross. Before, no crate appeared, and the match had one random crate fewer until that crate's lifetime ran out and a replacement was placed.
