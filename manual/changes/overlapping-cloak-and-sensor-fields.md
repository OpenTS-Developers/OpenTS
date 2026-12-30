---
title: Fix gaps in overlapping cloak and sensor fields, and captured sensor arrays
category: fix
release: 0.2.0
targets:
- type: system
  id: cloaking
  effect: changed
- type: key
  id: SensorArray
  effect: changed
- type: key
  id: CloakGenerator
  effect: changed
credit: [ZivDero]
---

Where two [cloak generators](/systems/cloaking/#cloak-generators) or two [sensor arrays](/systems/cloaking/#sensor-coverage) of the same player overlap, losing one of them no longer affects the cells that the other one also covers. Before, these cells were no longer cloaked until the field of the other generator had grown over them again. With sensor arrays, they only stayed covered if the other one was working at that moment.

A captured sensor array now stops working for its old owner. The new owner gets its coverage immediately if it is working at that moment. Before, the old owner had the coverage for the rest of the game. The new owner had none until a cloak field had finished growing or another sensor array was removed.
