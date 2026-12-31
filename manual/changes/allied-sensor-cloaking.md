---
title: Fix buildings being uncloaked by the detectors of allies
category: fix
release: 0.1.0
targets:
- type: system
  id: cloaking
  effect: changed
- type: key
  id: Sensors
  effect: changed
credit: [ZivDero, Rampastring]
---

A cloaked building is no longer uncloaked by a [detector](/systems/cloaking/#detectors) whose owner is allied with the owner of the building, and it can cloak again next to one. Before, only the owner's detectors didn't uncloak it. For units, this already worked.
