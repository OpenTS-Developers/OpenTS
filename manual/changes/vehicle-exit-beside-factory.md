---
title: Vehicle factories without WeaponsFactory put vehicles on a free cell beside them
category: feature
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: WeaponsFactory
  effect: changed
credit:
- ZivDero
---

A building with `Factory=UnitType` and without [`WeaponsFactory=yes`](/keys/weaponsfactory/) now puts each finished vehicle on a free cell [next to it](/systems/production/#vehicles) where the vehicle can stand, if possible on the side of the rally point. The vehicle then drives to the rally point. If there is no free cell, it waits until there is one.

This only affects mods, because all original vehicle factories have `WeaponsFactory=yes`.
