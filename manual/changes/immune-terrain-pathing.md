---
title: Fix vehicles trying to shoot trees and rocks with Immune=yes out of their way
category: fix
release: 0.1.0
targets:
- type: system
  id: movement-and-terrain
  effect: changed
credit: [ZivDero, Rampastring]
---

Vehicles now go around terrain objects with [`Immune=yes`](/keys/immune/#scope-aircrafttype), even if the warhead of their weapon has [`Wood=yes`](/keys/wood/). They still shoot at other terrain objects that are [in their way](/systems/movement-and-terrain/#obstacles) if they have such a warhead.
