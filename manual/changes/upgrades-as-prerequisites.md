---
title: Fix upgrades not counting as Prerequisite and AuxBuilding
category: fix
release: 0.3.0
targets:
- type: key
  id: Prerequisite
  effect: changed
- type: key
  id: AuxBuilding
  effect: changed
credit:
- ZivDero
---

An [upgrade](/systems/base-adjacency/#upgrades) in `Prerequisite` only counted on the newest building of the player, and an upgrade in `AuxBuilding` never did. Now it counts on every building that is switched on.
