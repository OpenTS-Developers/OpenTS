---
key: SensorArray
summary: Makes the building show cloaked enemies around it to its owner.
section: cloaking#sensor-coverage
see_also: [SensorsSight, CloakRadiusInCells, ImmuneToEMP]
when_omitted:
  kind: value
  value: "no"
---

`SensorArray=yes` also makes the building behave like a deployed vehicle: for example, the vehicle turns east before it deploys, and with [`UndeploysInto`](/keys/undeploysinto/) and a [`Buildup`](/keys/buildup/), it can undeploy in every type of game. A normal building only needs [`SensorsSight`](/keys/sensorssight/), but then it can't show a [radius ring](/systems/cloaking/#radius-ring).

On an [upgrade](/keys/powersupbuilding/), the key has no effect.
