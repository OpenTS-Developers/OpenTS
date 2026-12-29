---
key: TiberiumSpreads
summary: Lets Tiberium spread to new cells in a mission.
section: tiberium#growth-on-a-map
see_also: [TiberiumGrowthEnabled, SpreadPercentage]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, Tiberium can still grow in the cells where it already is.

To stop it from spreading in skirmish and multiplayer, set [`SpreadPercentage=0`](/keys/spreadpercentage/) on each Tiberium type in the map.

`TiberiumSpreads` has no effect in `[General]`.
