---
key: Range
scope: weapontype
label: Weapons
summary: How far the weapon can fire, in cells.
section: weapons#weapons
see_also: ["MinimumRange", "ProjectileRange", "Speed", "GuardRange", "system:target-selection"]
when_omitted:
  kind: value
  value: "0"
---

The actual range is a third of a cell shorter than this value. To hit a vehicle in the next cell, the weapon needs a `Range` of at least `1.34`, or `1.75` diagonally.

The distance is measured from center to center, and includes the difference in height, unless the unit that fires is in the air. The range against buildings is longer: a quarter of a cell more for each cell of the width and of the height of their foundation.

With [`Arcing=yes`](/keys/arcing/) on the projectile, the weapon can fire at everything that its arc reaches. On level ground, that is up to 20 percent farther than `Range`, and less if the target is higher. The shorter range and the bonus against buildings don't apply then. It can't fire at targets on a bridge that is three or more height levels above it.

Next to a cliff, the angle can be too steep to fire: the horizontal distance to the target has to be greater than the difference in height. This doesn't apply to units that fire from the air. If the target is higher, it also doesn't apply to projectiles with [`AA=yes`](/keys/aa/) or `Arcing=yes`.

Units don't attack buildings whose `Primary` weapon has `Range=0` by themselves. So a building that isn't worth attacking can have such a weapon. Players can still order an attack.

`Range` also sets how far away units look for targets, unless they have a [`GuardRange`](/keys/guardrange/).
