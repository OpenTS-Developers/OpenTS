---
key: SensorsSight
summary: The radius in cells within which the owner can detect cloaked objects.
see_also: [Sensors, SensorArray, CloakRadiusInCells, AS, "system:cloaking"]
when_omitted:
  kind: value
  value: "0"
---

```ini title="rules.ini"
[MYSHIP]          ; example UnitType
SensorsSight=5
```

This ship senses cells less than five cells from its center as it moves. Its owner can see a cloaked submarine there without forcing it to surface. To shoot at the submarine while it is [submerged](/systems/target-selection/#target-kinds), the ship still needs a weapon with an [`AS=yes`](/keys/as/) projectile.

A positive value gives infantry, vehicles, aircraft and structures [sensor coverage](/systems/cloaking/#sensor-coverage). At zero or below, only a [`SensorArray=yes`](/keys/sensorarray/) structure gets coverage, using [`CloakRadiusInCells`](/keys/cloakradiusincells/) instead. A structure senses only while it is [operational](/systems/power/#defenses), whether or not it sets `SensorArray=yes`.

[`Sensors=yes`](/keys/sensors/) separately forces nearby enemies to uncloak. Leave it off if the object should only sense them. Infantry default to `Sensors=yes`, so set `Sensors=no` explicitly on a soldier.
