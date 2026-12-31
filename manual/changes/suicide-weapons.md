---
title: Allow weapons to make a unit self-destruct instead of firing
category: feature
release: 0.3.0
targets:
- type: key
  id: Suicide
  scope: weapontype
  effect: added
- type: key
  id: DeleteOnSuicide
  effect: added
credit: [JoyfulShush, CCHyper, ZivDero]
---

A unit or building with a [`Suicide=yes`](/keys/suicide/#scope-weapontype) weapon takes damage equal to its `Strength` when it would fire, and is destroyed as usual. With [`DeleteOnSuicide=yes`](/keys/deleteonsuicide/) on the same weapon, it disappears without an explosion.
