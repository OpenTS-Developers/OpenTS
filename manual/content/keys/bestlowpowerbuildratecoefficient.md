---
key: BestLowPowerBuildRateCoefficient
summary: Highest build speed during low power, as a share of the normal speed.
section: power#build-speed
see_also: ["WorstLowPowerBuildRateCoefficient", "MinProductionSpeed"]
when_omitted:
  kind: value
  value: ".75"
---

With the default, production slows down to 75% as soon as a little power is missing. With `1`, it slows down gradually instead.
