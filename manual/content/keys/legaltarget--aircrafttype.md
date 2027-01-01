---
key: LegalTarget
scope: aircrafttype
label: Units, buildings, terrain objects and walls
summary: "Lets players attack this without holding Ctrl. With no, units and buildings aren't attacked automatically either."
section: target-selection#legal-targets
when_omitted:
  kind: context-dependent
  note: "`yes` for units, buildings and overlays. `no` for terrain objects, except those with [`IsVeinhole=yes`](/keys/isveinhole/), which always use `yes`."
---

`LegalTarget=no` doesn't protect a unit or building from everything. Explosions still damage it, enemies return fire when it attacks them, and the AI can still choose it as a target for its Ion Cannon. AI aircraft can still attack such vehicles, and AI teams such buildings if their script names this type of building.

Of the overlays, only walls use this setting. Others never get the attack cursor unless the player holds Ctrl.
