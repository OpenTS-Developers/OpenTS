---
key: RepairBay
summary: Service depot that damaged aircraft of the AI and vehicles on the Repair mission look for.
section: repair#service-depots
when_omitted:
  kind: value
  value: "none"
---

:::danger
Always set it. If your mod has no service depots, use a building that nobody can build. Without it, the game crashes when a damaged aircraft of the AI looks for a service depot or a vehicle gets the `Repair` mission. It can also crash when a harvester finds no more Tiberium.
:::

Players can send units to any building with [`UnitRepair=yes`](/keys/unitrepair/), and damaged AI vehicles on guard look for any of them too.

You can only set one building. If your mod has several service depots, the aircraft of the AI only look for this one. They choose the nearest one of their owner and allies, but only if their owner has one too.
