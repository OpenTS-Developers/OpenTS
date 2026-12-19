---
title: Set how much damage a Tiberium type deals to infantry
category: feature
release: 0.3.0
targets:
- type: key
  id: DamageToInfantry
  effect: added
credit: [JoyfulShush, ZivDero]
---

`DamageToInfantry` in a Tiberium type's `rules.ini` section sets the damage infantry take each time they finish moving into one of its cells. `0`, or a negative value other than `-1`, stops the damage. A type without the key deals a tenth of its `Power`, at least 1, as before.

ZivDero is credited for the Vinifera feature this follows.
