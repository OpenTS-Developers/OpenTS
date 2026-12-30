---
key: Weeder
scope: unittype
label: Vehicles
summary: Makes the vehicle collect veins.
section: veins#vein-harvesting
see_also: ["system:harvesting", "Harvester", "Storage", "Dock"]
when_omitted:
  kind: value
  value: "no"
---

Don't combine it with [`Harvester=yes`](/keys/harvester/#scope-unittype): the vehicle then drives to veins but can't harvest them.
