---
title: Fix veteran crates promoting units and buildings with Trainable=no
category: fix
release: 0.1.0
targets:
- type: system
  id: veterancy
  effect: changed
- type: key
  id: Trainable
  effect: changed
credit: [ZivDero, Iran, CCHyper]
---

Veteran crates now only promote units and buildings with [`Trainable=yes`](/keys/trainable/), which is the default for units, but not for buildings. Before, they promoted all units and buildings near the crate. It still doesn't matter who owns them.

If crates should promote a building, set `Trainable=yes` in its section in `rules.ini`.
