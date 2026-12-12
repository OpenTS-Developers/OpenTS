---
title: Make a weapon destroy its firer instead of firing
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

Set `Suicide=yes` in a weapon type's section of `rules.ini` to make its firer destroy itself instead of firing. The firer takes damage equal to its maximum strength and dies with its usual death effects; `DeleteOnSuicide=yes` removes it outright instead, with no death effects. Vinifera's implementation fires the weapon, an unintended effect.
