---
title: New countries can build without ActsLike, and ActsLike accepts country names
category: fix
release: 0.2.0
targets:
- type: key
  id: ActsLike
  effect: changed
credit: [ZivDero, AlexB]
---

Without [`ActsLike`](/keys/actslike/) in the map, a house now acts as its own country. Before, this depended on the first three letters of the country's name: `GDI` meant GDI, `Nod` meant Nod, and all others acted as no country. So in multiplayer, where `ActsLike` isn't read, the Construction Yard of a third country couldn't build anything, and a country named `GDI-Reserve` acted as GDI.

A house of a country with [`MultiplayPassive=yes`](/keys/multiplaypassive/) now acts as no country, unless the map sets `ActsLike`.

You can now also enter the name of a country in `ActsLike`. Before, any name was read as `0`, the first country.

AlexB is credited for the patch in ts-patches that first gave each country its own number here.
