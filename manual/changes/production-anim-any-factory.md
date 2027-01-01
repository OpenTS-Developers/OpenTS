---
title: Allow barracks and all vehicle factories to play a production animation
category: feature
release: 0.2.0
targets:
- type: key
  id: ProductionAnim
  effect: changed
credit: [ZivDero, Rampastring]
---

[`ProductionAnim`](/keys/productionanim/) in `art.ini` now also plays when finished infantry leaves a barracks, or a finished vehicle leaves a factory without `WeaponsFactory=yes`. Before, only Construction Yards, refineries, service depots and war factories with `WeaponsFactory=yes` played it.

Aircraft factories still don't play it. Neither do hospitals and armories when infantry leaves them, unless they also build infantry.
