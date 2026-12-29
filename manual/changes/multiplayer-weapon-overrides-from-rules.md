---
title: The 155mm weapon and ARTYHE warhead no longer have fixed values in skirmish and multiplayer
category: balance
release: 0.2.0
targets:
- type: key
  id: Verses
  effect: changed
- type: key
  id: ProneDamage
  effect: changed
- type: key
  id: Damage
  effect: changed
- type: key
  id: ROF
  effect: changed
breaking: true
migration:
- 'Set `Damage=115` and `ROF=150` in the section `[155mm]` of `mplayer.ini` to keep the previous values in skirmish and multiplayer.'
- 'Set `Verses=40%,85%,68%,35%,35%` and `ProneDamage=30%` in the section `[ARTYHE]` of `mplayer.ini` for the same reason.'
credit:
- ZivDero
---

Outside of missions, the game replaced some values of the weapon `155mm` and the warhead `ARTYHE` with its own. Now it uses [`Damage`](/keys/damage/), [`ROF`](/keys/rof/), [`Verses`](/keys/verses/) and [`ProneDamage`](/keys/pronedamage/) from the rules in every type of game.

With the original rules, artillery in skirmish and multiplayer now does more damage per shot, fires more often, and does much more damage to targets without armor and to infantry that is lying down.
