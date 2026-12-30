---
key: RechargeTime
summary: Time that the superweapon takes to charge, in minutes at 15 fps.
section: superweapons#new-superweapons
see_also: [UseChargeDrain, ChargeToDrainRatio]
when_omitted:
  kind: value
  value: "5"
---

For almost no wait, set it to `0.01`. A value of `0` is ignored: the superweapon uses the time from an earlier rules file, or the default.

With [`UseChargeDrain=yes`](/keys/usechargedrain/), a longer time also lets the superweapon stay active longer.
