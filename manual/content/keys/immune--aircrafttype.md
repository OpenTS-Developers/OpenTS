---
key: Immune
scope: aircrafttype
label: Units, buildings and terrain objects
summary: Makes this unit, building or terrain object immune to weapons and most other damage.
section: warheads#immunity
when_omitted:
  kind: context-dependent
  note: "`no` for units, buildings and terrain objects."
---

Healing weapons have no effect on it either, and buildings don't lose health because of low power.

Units still attack immune units and buildings automatically. Set [`LegalTarget=no`](/keys/legaltarget/#scope-aircrafttype) if they should ignore them.

Some damage ignores `Immune=yes`, for example:

- demolition charges
- Tiberium that poisons infantry
- laser fences and active firestorm walls
- hunter seekers
- trains that run into something
- being crushed by a vehicle
- collapsing bridges, for the units on and under them
- triggers that destroy units or buildings

Terrain objects with `Immune=yes`, and buildings with both `Immune=yes` and [`BridgeRepairHut=yes`](/keys/bridgerepairhut/), don't take this damage either.

:::danger
Don't use the trigger action [Destroy attached building](/mapping/actions/taction-destroy-object/) on a building with `Immune=yes` and `BridgeRepairHut=yes`, or the game freezes.
:::
