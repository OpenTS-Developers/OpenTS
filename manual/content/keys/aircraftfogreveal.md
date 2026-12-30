---
key: AircraftFogReveal
summary: How far aircraft with a Sight of 0 remove the fog of war while they fly, in cells.
section: map-visibility#fog-of-war
see_also: [VeteranSight, EliteSight]
when_omitted:
  kind: value
  value: "6"
---

Use it for aircraft that shouldn't explore the map. Without the fog of war, they reveal nothing unless they fire.

Set their [`Sight`](/keys/sight/) to exactly `0`: it doesn't work with `-1`. A [`VeteranSight`](/keys/veteransight/#scope-aircrafttype) or [`EliteSight`](/keys/elitesight/) above `0` gives them normal sight at that rank, and they then remove the shroud too.
