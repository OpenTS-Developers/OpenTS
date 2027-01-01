---
title: Allow up to 64 facings for SHP vehicles and weapon animations
category: feature
release: 0.2.0
targets:
- type: key
  id: Facings
  effect: changed
- type: key
  id: TurretFacings
  effect: added
- type: key
  id: StartTurretFrame
  effect: added
- type: key
  id: Anim
  effect: changed
credit: [ZivDero, CCHyper]
---

With [`Facings`](/keys/facings/) set to `16`, `32` or `64`, an SHP vehicle is now drawn in the direction that it points. Before, it always showed its first facing, as it still does with any number other than these and `8`.

The list in [`Anim`](/keys/anim/) of a weapon can now also have 16, 32 or 64 animations, one for each direction. Before, this only worked with 8.

The new settings [`TurretFacings`](/keys/turretfacings/) and [`StartTurretFrame`](/keys/startturretframe/) in `art.ini` set how many directions the turret of an SHP vehicle has and where its frames start. By default, turrets are drawn as before, so existing artwork doesn't have to be changed.
