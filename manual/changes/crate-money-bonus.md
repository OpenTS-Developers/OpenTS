---
title: Add a setting for the random extra money from crates
category: feature
release: 0.2.0
targets:
- type: key
  id: CrateMoneyBonus
  effect: added
- type: system
  id: crates
  effect: changed
credit: [ZivDero, Rampastring]
---

[`CrateMoneyBonus`](/keys/cratemoneybonus/) in `[CrateRules]` sets the highest random amount that is added to the money from a crate. With `0`, a money crate always gives the amount that is set for it in `[Powerups]`. In missions, crates usually give [`SoloCrateMoney`](/keys/solocratemoney/), which this setting doesn't change. Without this setting, crates give the same as before.

Rampastring is credited for the DTA patch that removed the random amount.
