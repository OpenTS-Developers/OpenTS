---
key: Accessibility
summary: The chance for more than one slope between high and low ground on a random map, in percent.
section: map-generation#cliffs-and-hills
see_also: [RegionSize, Ruggedness]
when_omitted:
  kind: value
  value: "0"
  note: At most one slope between two areas.
---

Where two areas at different heights meet, the generator tries to make one slope between them. `Accessibility` is the chance that it tries to make two or three.

If there is no room for a slope, ground units may not be able to get to an area, even with `100`.

Bridges don't depend on this setting.
