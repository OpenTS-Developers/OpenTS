---
key: IsCoreDefender
scope: buildingtype
label: Buildings
summary: Makes the building immune to EMPs by default, and lets it stand on the cell of its vehicle.
section: deploying#core-defender
see_also: [DeploysInto, UndeploysInto, "ImmuneToEMP", "system:emp-pulse"]
when_omitted:
  kind: value
  value: "no"
---

It is a [special type](/systems/deploying/#special-types): its vehicle turns south before it deploys, and with [`UndeploysInto`](/keys/undeploysinto/), it can undeploy in every type of game.

To remove the immunity, set [`ImmuneToEMP=no`](/keys/immunetoemp/).
