---
title: Fix the build queue stopping one unit short of the build limit
category: fix
release: 0.2.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: BuildLimit
  effect: changed
credit: [ZivDero, Rampastring]
---

With `BuildLimit=3` on infantry, a vehicle or an aircraft, no such unit on the map and one in production, players could only queue one more. Now they can queue two, so the units that they own and have in production or in the queue can reach a positive [`BuildLimit`](/keys/buildlimit/).

Rampastring is credited for the ts-patches fix this follows.
