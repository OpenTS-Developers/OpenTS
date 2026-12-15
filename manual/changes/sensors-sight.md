---
title: Detect cloaked enemies with mobile sensors
category: feature
release: 0.3.0
targets:
- type: key
  id: SensorsSight
  effect: added
- type: key
  id: SensorArray
  effect: changed
- type: key
  id: CloakRadiusInCells
  effect: changed
- type: system
  id: cloaking
  effect: changed
- type: system
  id: power
  effect: changed
credit: [ZivDero]
---

In a vehicle, infantry, aircraft or structure section of `rules.ini`, set `SensorsSight=` to a positive radius in cells to let the owner detect cloaked enemies without uncloaking them. Coverage moves with the object. On a sensor array, this radius replaces the cloak radius for detection.
