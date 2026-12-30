---
key: Harvester
scope: unittype
label: Vehicles
summary: Makes the vehicle collect Tiberium and unload it at a refinery.
section: harvesting#harvesters
see_also: ["Storage", "Dock", "Weeder"]
when_omitted:
  kind: value
  value: "no"
---

Don't set [`Passengers`](/keys/passengers/) for a harvester, or it never unloads its Tiberium.

Don't combine `Harvester=yes` with [`Weeder=yes`](/keys/weeder/#scope-unittype): the vehicle then drives to veins but can't harvest them.
