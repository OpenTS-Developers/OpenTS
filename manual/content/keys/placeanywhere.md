---
key: PlaceAnywhere
summary: Allows the building on any ground, even on top of units, trees and other buildings.
section: base-adjacency#ground
see_also: [Buildable, DeploysInto]
when_omitted:
  kind: value
  value: "no"
---

Players can still only place it in their [build area](/systems/base-adjacency/#build-area) and not under the shroud. The cursor shows blocked cells in red as usual, but the building can be placed there.

It also works when a vehicle deploys into the building.

Buildings that are on a map from the start don't need it. It only matters for them if a trigger or the AI builds them again later.
