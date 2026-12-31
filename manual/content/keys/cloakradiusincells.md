---
key: CloakRadiusInCells
summary: Radius of the field of a cloak generator, or range of a sensor array, in cells.
section: [cloaking#cloak-generators, cloaking#sensor-coverage]
when_omitted:
  kind: value
  value: "20"
---

With `0`, a cloak generator has no field, and a sensor array only has sensors if it has a [`SensorsSight`](/keys/sensorssight/).

The field of a cloak generator is normally only round up to a radius of `17`. Larger ones are cut off on all four sides, about 17 cells from the building, unless another building in `rules.ini` has an even higher value. The range of a sensor array isn't cut off.

The maximum is `127`.
