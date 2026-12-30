---
title: Firepower bonuses now also apply to railgun beams
category: fix
release: 0.2.0
targets:
- type: key
  id: AmbientDamage
  effect: changed
credit: [ZivDero, Rampastring]
---

If a railgun beam does positive damage ([`AmbientDamage`](/keys/ambientdamage/)), it now gets the same firepower bonuses as the shot itself: from crates, rank, the [`Firepower`](/keys/firepower-housetype/) of the country and the [`FirePower`](/keys/firepower-difficulty-settings/) of the difficulty level. Before, none of them changed it.

Rampastring is credited for the Vinifera fix that this follows.
