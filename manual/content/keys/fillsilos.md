---
key: FillSilos
summary: Gives players stored Tiberium at the start of the game, worth about as much as their credits.
section: harvesting#filled-silos
see_also: [Storage]
when_omitted:
  kind: value
  value: "no"
---

Players get no more Tiberium than their [`Storage`](/keys/storage/) can hold. It is always the first type in `[Tiberiums]`.

In skirmish and multiplayer, the AI gets credits instead of Tiberium, but it also needs a building with `Storage`.

Credits that a player brings from the previous mission ([`CarryOverMoney`](/keys/carryovermoney/)) aren't counted.
