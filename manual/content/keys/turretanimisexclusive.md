---
key: TurretAnimIsExclusive
summary: Shows the turret animation of a building only while its weapon charges or is charged.
section: weapons#charging-animation
see_also: ["TurretAnim", "ActiveAnimTwo", "TurretChargeAnimRate", "Charges"]
when_omitted:
  kind: value
  value: "no"
---

Only set it on buildings whose primary weapon has [`Charges=yes`](/keys/charges/). On all others, the turret animation never appears.
