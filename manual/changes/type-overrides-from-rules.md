---
title: The Mammoth Mk. II, walls and three others now use their values from rules.ini
category: balance
release: 0.2.0
targets:
- type: key
  id: BaseNormal
  effect: changed
- type: key
  id: Strength
  effect: changed
- type: key
  id: Cost
  effect: changed
- type: key
  id: Explodes
  effect: changed
- type: key
  id: GuardRange
  effect: changed
breaking: true
migration:
- 'Set `Strength=1200` in the `[HMEC]` section of `rules.ini` to keep the previous value.'
- 'Set `Cost=250` in the `[GAFSDF]`, `[GAWALL]` and `[NAWALL]` sections of `rules.ini`.'
- 'Set `Explodes=yes` in the `[E2]` section of `rules.ini`.'
- 'Set `BaseNormal=no` in the `[NAFNCE]` section of `rules.ini`.'
credit:
- ZivDero
---

In OpenTS 0.1.0, some values of `HMEC`, `GAFSDF`, `GAWALL`, `NAWALL`, `E2`, `NAFNCE` and `NAPOST` were fixed, in missions as well as in multiplayer. Now these types use the [`Strength`](/keys/strength/), [`Cost`](/keys/cost/), [`Explodes`](/keys/explodes/), [`BaseNormal`](/keys/basenormal/) and [`GuardRange`](/keys/guardrange/) from `rules.ini` in every type of game. The migration steps bring the old values back.

Two of the fixed values need no change, because the original rules have the same ones: `GuardRange=5` for `GAFSDF`, `GAWALL` and `NAWALL`, and `BaseNormal=no` for `NAPOST`.
