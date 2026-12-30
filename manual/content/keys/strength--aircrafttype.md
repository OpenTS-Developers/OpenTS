---
key: Strength
scope: aircrafttype
label: Units, buildings and terrain objects
summary: The maximum health of this unit, building or terrain object.
section: warheads#armor-types
when_omitted:
  kind: context-dependent
  note: "`0` for units and buildings. Terrain objects, such as trees, use [`TreeStrength`](/keys/treestrength/)."
---

Set it on every unit and building, because weapons can't damage or destroy anything with `0`.

:::danger
Vehicles, aircraft and buildings that can be repaired need a `Strength` of at least [`RepairStep`](/keys/repairstep/), or the game crashes when the repair starts.
:::
