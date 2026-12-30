---
title: Fix jumpjets still moving after an ion storm has destroyed them
category: fix
release: 0.1.0
targets:
- type: system
  id: ion-storms
  effect: changed
credit:
- ZivDero
- AlexB
---

A jumpjet now stops moving immediately if an [ion storm](/systems/ion-storms/#units) destroys it in the air. Before, it could still move and reveal the map during the same frame.
