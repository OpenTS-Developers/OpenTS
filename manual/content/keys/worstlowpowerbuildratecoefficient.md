---
key: WorstLowPowerBuildRateCoefficient
summary: Lowest build speed during low power, unless MinProductionSpeed is higher.
section: power#build-speed
see_also: ["BestLowPowerBuildRateCoefficient", "MinProductionSpeed"]
when_omitted:
  kind: value
  value: ".3"
---

With the default values it has no effect, because [`MinProductionSpeed`](/keys/minproductionspeed/) is higher.
