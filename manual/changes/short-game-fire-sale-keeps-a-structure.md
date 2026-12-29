---
title: The AI keeps one building in a Short Game while it still has an army
category: balance
release: 0.2.0
targets:
- type: key
  id: FireSaleKeepThreshold
  effect: added
- type: key
  id: FireSaleStructureWeight
  effect: added
credit: [ZivDero, Rampastring]
---

In a Short Game, an AI that [sold its base](/systems/base-attacked/#fire-sale) was defeated as soon as the last building was sold. Now it keeps one building and fights on while its remaining units and buildings add up to at least 8. Each vehicle and infantry unit on the map adds 1 to them, and so does a vehicle that is deployed as a building. Each other building that isn't being sold yet adds 2. If a building that can't be sold is still there, the AI doesn't keep another one.

In `[AI]`, [`FireSaleKeepThreshold`](/keys/firesalekeepthreshold/) sets the minimum total, and [`FireSaleStructureWeight`](/keys/firesalestructureweight/) sets the value of buildings that normally count as 2. With `FireSaleKeepThreshold=0`, the AI sells everything, as before.

Rampastring wrote the ts-patches change that this is based on.
