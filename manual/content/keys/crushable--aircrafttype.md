---
key: Crushable
scope: aircrafttype
label: Units, buildings and other objects
summary: Lets vehicles with Crusher crush this unit, building, overlay or terrain object by driving over it.
section: movement-and-terrain#crushing
see_also: ["CrushSound", "Crusher"]
when_omitted:
  kind: context-dependent
  note: "`yes` for infantry, `no` for everything else."
---

A crushed [wall](/systems/walls-and-gates/) section is destroyed immediately, even if it is undamaged. Other overlays aren't destroyed and can be crushed again.

Units with [`MovementZone`](/keys/movementzone/) `Normal`, `Infantry` or `Amphibious` usually go around overlays with `Crushable=yes`, even if they could cross them otherwise.

The vehicle has to get closer than half a cell to the center of a unit or building, so this often doesn't work for buildings that are larger than one cell. A crushed building disappears without an explosion.

Vehicles normally only drive over a crushable tree or rock if infantry can't walk past it in the same cell and the vehicle has `MovementZone=Destroyer` or `AmphibiousDestroyer`.
