---
key: DeploySound
scope: buildingtype
label: Buildings
summary: Sound when the construction animation of the building starts.
section: deploying#deploying
see_also: [AuxSound1, UndeploySound]
when_omitted:
  kind: value
  value: none
  note: The building uses its `AuxSound1` instead.
---

All players near the building can hear it, and it also plays when the building is placed from the sidebar.

[`AuxSound1`](/keys/auxsound1/) sets the same sound. If a building has both, `DeploySound` is used.
