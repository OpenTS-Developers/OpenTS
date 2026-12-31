---
title: Fix carryalls with a vehicle not being attacked near the ground
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
- type: system
  id: target-selection
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

A [carryall](/systems/transports/#carryalls) that hovers with a vehicle just above the ground is now an automatic target for the same weapons as a landed aircraft. Before, most enemies ignored it unless they were ordered to attack. Repair vehicles now repair it there too, and the AI's vehicle thieves steal it.

JoyfulShush is credited for the Vinifera fix that this follows.
