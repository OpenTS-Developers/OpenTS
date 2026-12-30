---
title: Health bars now appear under the mouse pointer, and rank symbols are always visible
category: feature
release: 0.2.0
targets:
- type: system
  id: veterancy
  effect: changed
- type: key
  id: EnemyHealth
  effect: changed
credit:
- ZivDero
- AlexB
- dkeeton
---

A unit or building now shows its health bar when the mouse pointer is over it, even if it isn't selected.

[Rank symbols](/systems/veterancy/#rank-symbols) and the cross of infantry with a healing weapon are now visible all the time. The owner, allies and observers see both marks. Enemies only see the rank symbol of a building that one of their spies has entered.

None of these marks appear under the shroud or fog of war, or on units and buildings of other players that are invisible, or cloaked and not detected. [`EnemyHealth=no`](/keys/enemyhealth/) doesn't hide them either, because this key has no effect. Passenger pips, the group number and the word "Primary" still only appear on selected units and buildings.
