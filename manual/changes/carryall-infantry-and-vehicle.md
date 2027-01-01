---
title: Fix carryalls treating infantry passengers like a picked-up vehicle
category: fix
release: 0.3.0
targets:
- type: key
  id: Carryall
  effect: changed
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

A carryall with [`Passengers`](/keys/passengers/) dropped infantry off like a vehicle and drew it below itself. If it carried both, it could drop off the infantry instead of the vehicle. Now only the vehicle hangs below the carryall and is dropped off, and infantry gets out like from any other aircraft.

A carryall with a vehicle can now only enter service depots. Before, players could also order it onto a helipad.
