---
title: Let a shared-control ally pack up a structure
category: fix
release: 0.3.0
targets:
- type: system
  id: shared-control
  effect: changed
- type: system
  id: network-packet-validation
  effect: changed
credit:
- JoyfulShush
---

An ally with shared control could select one of your structures and give it a move order, but the structure did not pack up. The move order now runs the structure's undeploy, so a structure that can pack up becomes its vehicle. Selling, repairing and turning power on or off still stay with the owner.
