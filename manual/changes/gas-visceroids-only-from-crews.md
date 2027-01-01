---
title: Fix gas turning buildings, trees and vehicles without a crew into visceroids
category: fix
release: 0.3.0
targets:
- type: key
  id: TiberiumDeathToVisceroid
  effect: changed
- type: key
  id: Crewed
  effect: changed
- type: system
  id: tiberium
  effect: changed
credit:
- ZivDero
- Rampastring
---

[Gas](/systems/particle-systems/#gas) now only turns infantry, and vehicles, buildings and landed aircraft with [`Crewed=yes`](/keys/crewed/), into visceroids. Before, trees and vehicles without a crew could turn into one too.

Rampastring is credited for the Vinifera fix that this follows.
