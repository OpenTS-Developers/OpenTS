---
key: DebrisMaximums
summary: Highest number of pieces of each type in DebrisTypes, in the same order.
section: debris#debris
see_also: [DebrisTypes, MaxDebris, MetallicDebris]
when_omitted:
  kind: value
  value: ""
---

:::danger
Enter a number for each type in [`DebrisTypes`](/keys/debristypes/), and none below `0`. Otherwise the game can crash when the unit or building is destroyed.
:::

To throw a type more often, set a number above [`MaxDebris`](/keys/maxdebris/), which is still the limit. With `MaxDebris=1` and a single type, `1` throws it half of the time, and `9` nine times out of ten.
