---
key: DamageRadius
scope: animtype
label: Animations
summary: Units and buildings in the cell where it lands take damage up to this distance, in leptons. Doesn't change the ExpireAnim explosion.
section: debris#extra-impact-effects
see_also: ["Damage", "Warhead", "Elasticity", "BounceAnim"]
when_omitted:
  kind: value
  value: "0"
---

The distances along the two axes of the map are added up: a unit that is 100 leptons away on both is 200 leptons away. With `512`, the damage normally hits every unit in the cell. Units in the cells around it are never hit.

If the debris lands on a bridge, this damages the units below the bridge, not those on it.
