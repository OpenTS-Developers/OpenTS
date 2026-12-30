---
key: Owner
summary: The countries that own a unit or building. They determine who can build it.
section: production#owners
when_omitted:
  kind: value
  value: ""
---

Without `Owner`, players can't build it, except with [`DoubleOwned=yes`](/keys/doubleowned/) in skirmish and multiplayer games.

Don't write spaces after the commas. With `GDI, Nod`, only GDI is in the list.

`Owner` also determines which units a player can get at the start of a skirmish or multiplayer game, from crates, and in the dropship loadout of a mission. The AI only plans buildings for its base that have its country in `Owner`.

Only the first 32 countries in `[Houses]` work here.
