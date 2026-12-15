---
title: An armed demolition charge blocks the player's sell order
category: fix
release: 0.3.0
targets:
- type: system
  id: capture
  effect: changed
- type: key
  id: UndeploysInto
  effect: changed
- type: key
  id: UndeploySound
  effect: changed
- type: key
  id: SellSound
  effect: changed
- type: key
  id: GenericClick
  effect: changed
credit:
- JoyfulShush
---

An armed demolition charge blocked every sale except the player's own sell order. A player's sell order now leaves the charged structure in place, and a move order cannot pack it up either; the countdown keeps running.
