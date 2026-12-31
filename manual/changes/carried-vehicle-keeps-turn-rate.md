---
title: Fix vehicles keeping the turn rate of the carryall that carried them
category: fix
release: 0.2.0
targets:
- type: key
  id: Carryall
  effect: changed
credit: [ZivDero]
---

A vehicle got the turn rate of the [carryall](/systems/transports/#carryalls) and kept it after it was dropped off. Now it turns with the carryall while it is carried, and at its own turn rate afterward.
