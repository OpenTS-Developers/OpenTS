---
key: Armory
summary: Promotes one infantryman at a time after a delay.
see_also: ["system:veterancy"]
when_omitted:
  kind: value
  value: "no"
---

You can send infantry below elite rank to your armory or an ally's. If the armory is busy, they [wait beside it](/systems/repair/#hospitals-and-armories). [`IRepairRate`](/keys/irepairrate/) sets the delay before promotion. At the default settings, one promotion takes about fourteen times as long as one hospital healing step.

The armory promotes infantry below rookie rank to veteran and promotes rookies and veterans directly to elite, subject to [`VeteranCap`](/keys/veterancap/). At the default cap of `1`, a rookie becomes a veteran and a veteran gains no rank. See [Promotion without kills](/systems/veterancy/#promotion-without-kills).

Set [`Ammo`](/keys/ammo/) to limit visits to each armory. Each admission counts even if the infantryman's rank cannot increase. Omit `Ammo` or set it to a negative value for unlimited visits.

Set a [rally point](/systems/production/#rally-points) to direct infantry after they leave the armory.
