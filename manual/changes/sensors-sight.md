---
title: Allow units and normal buildings to have sensors that detect cloaked enemies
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

[`SensorsSight`](/keys/sensorssight/) gives a unit or building [sensor coverage](/systems/cloaking/#sensor-coverage) with this radius in cells. Its player sees cloaked enemies there, and they stay cloaked. The coverage moves with the unit. On a sensor array, `SensorsSight` is used instead of [`CloakRadiusInCells`](/keys/cloakradiusincells/).
