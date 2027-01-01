---
key: MinProductionSpeed
summary: Lowest build speed during low power, unless WorstLowPowerBuildRateCoefficient is higher.
section: power#build-speed
when_omitted:
  kind: value
  value: ".5"
---

With `1`, low power doesn't slow down production. With a higher value, everyone builds faster all the time, even with enough power.

If this and [`WorstLowPowerBuildRateCoefficient`](/keys/worstlowpowerbuildratecoefficient/) are both `0`, a player who produces no power at all builds everything within seconds.
