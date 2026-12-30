---
key: ThreatAvoidanceCoefficient
summary: How much infantry or a vehicle avoids areas with dangerous enemies.
section: movement-and-terrain#finding-a-way
see_also: [AvoidThreats, ThreatPosed]
when_omitted:
  kind: value
  value: "0"
---

Units with `0` or a negative number ignore the danger. With a higher value, they make larger detours, even when a player gives the order.

How dangerous an area is depends on the [`ThreatPosed`](/keys/threatposed/) of all enemies in and around it. With a low `ThreatAvoidanceCoefficient`, units only avoid large groups or very dangerous enemies.

In a team with [`AvoidThreats=yes`](/keys/avoidthreats/), all members use `1` instead of their own value, even if theirs is higher.

It has no effect on aircraft or on jumpjets in the air.
