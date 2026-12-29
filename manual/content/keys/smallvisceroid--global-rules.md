---
key: SmallVisceroid
scope: global-rules
label: Global setting
summary: The vehicle that appears when infantry is killed by Tiberium, or anything is killed by gas.
section: tiberium#visceroids
see_also: ["TiberiumDeathToVisceroid", "LargeVisceroid"]
when_omitted:
  kind: value
  value: none
---

:::danger
Always set it. Otherwise the game crashes when Tiberium or gas kills something, unless the map has [`TiberiumDeathToVisceroid=no`](/keys/tiberiumdeathtovisceroid/).
:::

No visceroid appears if there is a vehicle in the cell.
