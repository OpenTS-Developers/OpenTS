---
key: Explodes
scope: aircrafttype
label: Units and buildings
summary: The unit or building damages everything around it when it is destroyed.
section: destruction-and-debris#exploding-units-and-buildings
see_also: [CollateralDamageCoefficient, Explosion, ExpSpread, Primary, MaxDebris]
when_omitted:
  kind: value
  value: "no"
---

Harvesters with `Explodes=yes` also spill the Tiberium that they carry, even without a weapon, unless there is a [harvester truce](/systems/harvesting/#harvester-truce).

Elite units use the warhead of their [`Elite`](/keys/elite/) weapon, if they have one.

The attacker that destroys the unit or building isn't damaged by the explosion, even if it stands right next to it.

The explosion is always at ground level. It doesn't damage units in the air unless the warhead has [`Volumetric=yes`](/keys/volumetric/), and if a unit explodes on a high bridge, the damage is done below the bridge. If the warhead has a [`CellSpread`](/keys/cellspread/), the explosion is where the unit was destroyed.
