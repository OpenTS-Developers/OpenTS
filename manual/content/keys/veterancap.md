---
key: VeteranCap
summary: "The highest experience that units and buildings can have: 1 for veteran, 2 for elite."
section: veterancy#promotion
when_omitted:
  kind: value
  value: "1"
---

With the default, nobody becomes elite, and [`EliteAbilities`](/keys/eliteabilities/), [`EliteSight`](/keys/elitesight/) and [`Elite`](/keys/elite/) have no effect. Below `1`, nobody gets promoted.

The limit also applies to [promotions without kills](/systems/veterancy/#promotion-without-kills), such as in an armory, and to units that are placed on a map with a rank.
