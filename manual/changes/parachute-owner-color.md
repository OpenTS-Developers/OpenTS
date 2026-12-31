---
title: Parachutes with AltPalette=yes now have the color of the unit's owner
category: feature
release: 0.3.0
targets:
- type: key
  id: AltPalette
  effect: changed
- type: key
  id: Parachute
  effect: changed
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

Before, a [`Parachute`](/keys/parachute/) with [`AltPalette=yes`](/keys/altpalette/) always had the first color in `[Colors]`.

This is based on ZivDero's version for Vinifera.
