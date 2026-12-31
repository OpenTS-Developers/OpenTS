---
title: Fix new factories becoming the primary factory without a click
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A new factory is no longer made the [primary factory](/systems/production/#primary-factory) automatically. Before, this happened to every new factory when its owner had more than one building of the type listed eighth in `[BuildingTypes]`. The previous primary factory stayed primary too, so a player could have several for the same units.

Without a primary factory, units come out of the last factory that can build them.
