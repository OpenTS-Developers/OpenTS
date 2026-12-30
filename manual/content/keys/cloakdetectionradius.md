---
key: CloakDetectionRadius
summary: How far around them jumpjets uncloak units and buildings, in cells.
section: cloaking#detectors
when_omitted:
  kind: value
  value: "0"
---

The area is a square: `3` covers 7 × 7 cells. With `0`, jumpjets still uncloak everything in the cell below them. Set a negative value to turn this off.

This applies to all units with the jumpjet [locomotor](/systems/locomotors/).
