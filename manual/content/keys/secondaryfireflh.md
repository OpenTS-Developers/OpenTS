---
key: SecondaryFireFLH
summary: The point from which the secondary weapon fires.
section: weapons#firing-position
see_also: ["Secondary", "SBarrelLength", "SBarrelThickness", "TurretOffset", "PrimaryFireFLH"]
when_omitted:
  kind: value
  value: 0,0,0
---

Set it for every unit or building with a secondary weapon. If it is missing, the game doesn't use [`PrimaryFireFLH`](/keys/primaryfireflh/) instead: the shots start at `0,0,0`, usually on the ground.
