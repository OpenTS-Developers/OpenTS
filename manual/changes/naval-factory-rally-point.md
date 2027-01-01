---
title: New and captured naval yards get a rally point on the water
category: feature
release: 0.3.0
targets:
- type: key
  id: WaterBound
  scope: buildingtype
  effect: changed
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A vehicle factory with [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) now gets a [rally point](/systems/production/#rally-points) on the water next to it when it is built or captured.
