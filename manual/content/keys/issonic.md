---
key: IsSonic
summary: Makes the weapon send a wave toward its target. The wave damages everything on the ground below it.
section: firing-geometry#sonic-weapons
see_also: ["AmbientDamage", "ROF", "Range", "Warhead"]
when_omitted:
  kind: value
  value: "no"
---

The wave can't damage aircraft in the air, so don't use a projectile with [`AA=yes`](/keys/aa/). Large buildings take more damage, once for each cell below the wave. It also damages [walls](/systems/walls-and-gates/), regardless of the warhead, and can make Tiberium with [`ChainReaction=yes`](/keys/chainreaction/) explode.

If the center of the target is more than about 8.5 cells away, the wave does no damage. Set `Range` lower than that, because weapons can fire at buildings from farther away than their `Range`. On a large building that fires the weapon, use `5` or less, because the distance is measured from its top corner.

The wave doesn't use the [`Damage`](/keys/damage/#scope-weapontype) of the weapon. But if `Damage` is less than `ROF` / 40, the AI doesn't build a base defense ([`IsBaseDefense=yes`](/keys/isbasedefense/)) with this primary weapon when it adds defenses to its base.

If the unit has an [`Elite`](/keys/elite/) weapon, the wave uses its `AmbientDamage` and warhead at elite rank.
