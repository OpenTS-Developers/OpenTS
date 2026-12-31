---
key: FireSaleStructureWeight
summary: How much each building adds to the AI's forces when it decides whether to keep one in a fire sale.
section: base-attacked#fire-sale
see_also: [FireSaleKeepThreshold]
when_omitted:
  kind: value
  value: "2"
---

Buildings with [`UndeploysInto`](/keys/undeploysinto/) that aren't Construction Yards always add `1` instead, like vehicles.
