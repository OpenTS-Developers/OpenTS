---
title: Allow warheads to spare the units and buildings of allies
category: feature
release: 0.3.0
targets:
- type: key
  id: AffectsAllies
  effect: added
- type: system
  id: warheads
  effect: changed
- type: system
  id: laser-fences
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- CCHyper
---

With [`AffectsAllies=no`](/keys/affectsallies/), a warhead doesn't damage the attacker's own units or buildings or those of allies, even when a player orders the attack. It doesn't heal them either.

CCHyper wrote the Vinifera feature that this is based on.
