---
key: HasRadialIndicator
scope: aircrafttype
label: Buildings
summary: Shows the range of the cloak generator or sensor array as a ring while it is selected.
section: cloaking#radius-ring
when_omitted:
  kind: value
  value: "no"
---

The size of the ring is always [`CloakRadiusInCells`](/keys/cloakradiusincells/). If a sensor array has a [`SensorsSight`](/keys/sensorssight/), set both to the same value, or the ring shows the wrong range.

There is no ring while the building is switched off.
