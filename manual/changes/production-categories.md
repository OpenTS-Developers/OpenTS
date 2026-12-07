---
title: Add naval and defense production
category: feature
release: 0.3.0
targets:
- type: key
  id: ProductionCategory
  effect: added
- type: key
  id: Naval
  effect: added
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A player can now build a naval vehicle while building another vehicle, and a defense while building another structure. A vehicle type with the new `Naval=yes` key is built only at a vehicle factory that also sets `Naval=yes`, and `ProductionCategory=Defense` gives a structure type its own queue at the construction yard. Rules that use neither key build as before, and computer houses do not build naval vehicles.
