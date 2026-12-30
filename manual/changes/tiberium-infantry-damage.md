---
title: Allow each Tiberium type to set its damage to infantry
category: feature
release: 0.3.0
targets:
- type: key
  id: DamageToInfantry
  effect: added
credit: [JoyfulShush, ZivDero]
---

[`DamageToInfantry`](/keys/damagetoinfantry/) sets the damage that infantry takes with every step into a cell with this Tiberium type. With `0`, or a negative number other than `-1`, infantry takes no damage. Without it, the damage is a tenth of the type's `Power` and at least 1, as before.

ZivDero wrote the Vinifera feature that this is based on.
