---
key: RepairStep
summary: Health that a building, vehicle or aircraft regains with each step of a repair.
section: repair#building-repair
when_omitted:
  kind: value
  value: "5"
---

:::danger
Set it to at least `1`, and not higher than the lowest [`Strength`](/keys/strength/#scope-aircrafttype) of all buildings, vehicles and aircraft that can be repaired. Otherwise the game can crash when one of them is repaired.
:::

Vehicles and aircraft that heal on Tiberium ([`TiberiumHeal=yes`](/keys/tiberiumheal/#scope-aircrafttype)) also regain this much per step. For infantry, set [`IRepairStep`](/keys/irepairstep/).
