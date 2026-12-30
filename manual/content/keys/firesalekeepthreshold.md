---
key: FireSaleKeepThreshold
summary: How strong the AI's forces have to be to keep one building when it sells its base in a Short Game.
section: base-attacked#fire-sale
see_also: [FireSaleStructureWeight, BaseUnit]
when_omitted:
  kind: value
  value: "8"
---

With `0`, the AI always sells everything, as it does in missions and without Short Game.

If the AI has a building that can't be sold because it has no [`Buildup`](/keys/buildup/), it doesn't keep another one.
