---
title: Add targeting permissions by armor class
category: feature
release: 0.3.0
targets:
- type: key
  id: ForceFire
  effect: added
- type: key
  id: PassiveAcquire
  effect: added
- type: key
  id: Retaliate
  effect: added
  scope: armortype
- type: key
  id: Retaliate
  effect: added
  scope: warheadtype
- type: system
  id: target-selection
  effect: changed
credit: [ZivDero]
---

A warhead can now say which armor classes its weapon may fire at with `ForceFire=`, which ones an object picks by itself with `PassiveAcquire=`, and which attackers it answers with `Retaliate=`. Each key takes a `yes` or `no` list in `Verses=` order, and a name such as `ForceFire.heavy=` sets one class. The same keys in an armor class's section set the default for warheads that do not mention the class.

The keys follow Vinifera.
