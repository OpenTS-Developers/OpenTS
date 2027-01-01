---
key: SmallVisceroid
scope: global-rules
label: Global setting
summary: The visceroid that appears when Tiberium or gas kills infantry, or gas kills something with a crew.
section: tiberium#visceroids
see_also: ["TiberiumDeathToVisceroid", "LargeVisceroid"]
when_omitted:
  kind: value
  value: none
---

:::danger
Always set it. Otherwise the game crashes when Tiberium or gas kills infantry, or gas kills something with [`Crewed=yes`](/keys/crewed/), unless the map has [`TiberiumDeathToVisceroid=no`](/keys/tiberiumdeathtovisceroid/).
:::

No visceroid appears if there is a vehicle in the cell.
