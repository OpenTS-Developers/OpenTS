---
key: ChargeToDrainRatio
summary: How long superweapons with UseChargeDrain can stay active, as a multiple of their charge time.
section: superweapons#charge-drain-superweapons
see_also: [UseChargeDrain, RechargeTime]
when_omitted:
  kind: value
  value: "3"
---

With `.5`, a superweapon that has charged completely stays active for half of its [`RechargeTime`](/keys/rechargetime/). With `0` or less, it turns off again immediately.
