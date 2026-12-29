---
title: Fix a second Reveal crate covering the map with shroud
category: fix
release: 0.1.0
targets:
- type: system
  id: crates
  effect: changed
credit: [ZivDero, Rampastring]
---

A `Reveal` crate now always reveals the map for the player who collects it. Before, it brought back the shroud if the player had already revealed the whole map. Only `Darkness` [crates](/systems/crates/#contents) still do that.
