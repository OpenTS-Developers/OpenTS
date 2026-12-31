---
title: Fix the settings for build speed during low power having no effect
category: fix
release: 0.2.0
targets:
- type: key
  id: BestLowPowerBuildRateCoefficient
  effect: changed
- type: key
  id: WorstLowPowerBuildRateCoefficient
  effect: changed
credit: [ZivDero, CCHyper]
---

The game ignored [`BestLowPowerBuildRateCoefficient`](/keys/bestlowpowerbuildratecoefficient/) and [`WorstLowPowerBuildRateCoefficient`](/keys/worstlowpowerbuildratecoefficient/), and always used `0.75` and `0.5`. Now they set the highest and the lowest [build speed](/systems/power/#build-speed) during low power.

With the original rules, the build speed is the same as before, because [`MinProductionSpeed=.5`](/keys/minproductionspeed/) replaces any lower value.

CCHyper is credited for the Vinifera option this follows.
