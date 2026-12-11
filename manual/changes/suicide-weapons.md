---
title: Make a weapon destroy the object that fires it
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

Set `Suicide=yes` on a weapon in `rules.ini` to make the object that fires it destroy itself, while the shot still goes out. The firer takes its full strength as damage and dies with its usual death effects. `DeleteOnSuicide=yes` removes the firer outright instead, with no death effects.
