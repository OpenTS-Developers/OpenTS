---
key: Refinery
summary: Makes the building play its ProductionAnim when a harvester has finished unloading.
section: harvesting#refineries
see_also: ["DockUnload", "Storage"]
when_omitted:
  kind: value
  value: "no"
---

With `Refinery=no`, harvesters leave as soon as they are empty.

If the foundation is wider than three cells, harvesters also need `Refinery=yes` to reach the [cell where they unload](/systems/harvesting/#dock-cell).
