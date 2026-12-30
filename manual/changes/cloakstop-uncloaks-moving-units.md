---
title: Fix units with CloakStop staying cloaked while they move
category: fix
release: 0.3.0
targets:
- type: key
  id: CloakStop
  effect: changed
- type: system
  id: cloaking
  effect: changed
credit:
- ZivDero
---

A unit with [`CloakStop=yes`](/keys/cloakstop/) now uncloaks when it moves, and cloaks again when it stands still. Before, the setting only kept it from starting to cloak while it moved.
