---
title: Allow vehicles to be excluded from being picked up by carryalls
category: feature
release: 0.2.0
targets:
- type: key
  id: Totable
  effect: added
- type: key
  id: Carryall
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, CCHyper]
---

Carryalls could pick up every allied vehicle. With [`Totable=no`](/keys/totable/), neither players nor the AI can pick up this type of vehicle with a [carryall](/systems/transports/#carryalls), and the cursor doesn't offer it.
