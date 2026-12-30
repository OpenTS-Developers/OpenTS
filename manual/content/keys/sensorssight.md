---
key: SensorsSight
summary: Range in which the unit or building shows cloaked enemies to its player, in cells.
section: cloaking#sensor-coverage
see_also: [Sensors, SensorArray, CloakRadiusInCells, AS]
when_omitted:
  kind: value
  value: "0"
---

With `0`, only a [sensor array](/keys/sensorarray/) has sensors.

Only cells closer than this value are covered. With `5`, a cell that is 5 cells away isn't.

Infantry can also [uncloak](/systems/cloaking/#detectors) enemies next to it, because its [`Sensors`](/keys/sensors/) is `yes` by default. Set `Sensors=no` if it should only show them to its player.
