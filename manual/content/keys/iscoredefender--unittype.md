---
key: IsCoreDefender
scope: unittype
label: Vehicles
summary: Makes the vehicle immune to EMPs by default, and gives it the selection brackets and health bar of a building.
section: deploying#core-defender
see_also: [SensorArray, "ImmuneToEMP", "system:emp-pulse"]
when_omitted:
  kind: value
  value: "no"
---

To remove the immunity, set [`ImmuneToEMP=no`](/keys/immunetoemp/). The size of the selection brackets can't be changed.
