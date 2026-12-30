---
title: Fix landed aircraft without ammo accepting attack orders
category: fix
release: 0.1.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit: [ZivDero, dkeeton]
---

An aircraft that is on the ground without ammo no longer accepts attack orders. In the air, or with ammo, nothing has changed.
