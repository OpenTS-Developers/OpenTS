---
key: Theater
scope: scenarios
label: Maps
summary: Theater of the map, such as TEMPERATE or SNOW, which determines its terrain and artwork.
section: mission-settings#map-area
see_also: [IceGrowthEnabled]
when_omitted:
  kind: context-dependent
  note: "The first theater in `[Theaters]`, normally `TEMPERATE`."
---

Enter the ID of a [theater](/systems/theaters/). With an unknown one, the map uses the first theater, and the [debug log](/using/debug-logging/) says `No theater is declared as`.

You can't simply change the theater of a finished map, because the numbers of the tiles mean something else in another theater, unless both have the same tile sets.
