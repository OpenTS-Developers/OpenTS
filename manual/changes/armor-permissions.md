---
title: Allow warheads to exclude armor types from attacks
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

Three new settings on a warhead have a `yes` or `no` for each armor type, in the same order as `Verses`:

- [`ForceFire`](/keys/forcefire/#scope-warheadtype): whether the weapon can be fired at it
- [`PassiveAcquire`](/keys/passiveacquire/#scope-warheadtype): whether units and buildings attack it by themselves
- [`Retaliate`](/keys/retaliate/#scope-warheadtype): whether they fire back at it

A line such as `ForceFire.heavy=no` sets a single armor type. In the section of an armor type, the same settings are the default for all warheads that have no value for it or for its `BaseArmor`.

These settings come from Vinifera.
