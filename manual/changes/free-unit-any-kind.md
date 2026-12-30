---
title: Allow buildings to come with free infantry or aircraft
category: feature
release: 0.2.0
breaking: true
targets:
- type: key
  id: FreeUnit
  effect: changed
credit: [ZivDero, dkeeton]
---

[`FreeUnit`](/keys/freeunit/) used to accept only vehicles. If several types share an ID, the game uses the first match in this order: vehicles, infantry, aircraft.

Infantry appears next to the building, as vehicles do. An aircraft appears on top of the building, and is docked there if the building has [`Helipad=yes`](/keys/helipad/) or [`HoverPad=yes`](/keys/hoverpad/). A building with `HoverPad=yes` and an aircraft as its `FreeUnit` never gets the one from [`PadAircraft`](/keys/padaircraft/), even if the player gets no aircraft or a refund instead. For example, a building that is on the map from the start then has none.

Only harvesters start harvesting now. Before, every free unit was ordered to do so.

With an unknown ID in `FreeUnit`, the building now comes without a unit, and the [debug log](/using/debug-logging/) notes it. The game used to give the player an empty vehicle with this ID. So make sure that the unit is in [the list for its type](/formats/rules-registries/#new-types).

dkeeton is credited for the ts-patches version this follows.
