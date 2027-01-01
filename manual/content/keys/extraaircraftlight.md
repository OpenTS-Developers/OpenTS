---
key: ExtraAircraftLight
summary: Makes all aircraft brighter than the ground, as a fraction of normal brightness.
section: lighting#unit-brightness
see_also: [ExtraUnitLight, ExtraInfantryLight]
when_omitted:
  kind: value
  value: "0"
---

A negative value makes them darker.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section `[AudioVisual]`, or it loses its decimals: `.2` becomes `0`.

If the map has a [`Level`](/keys/level/#scope-scenarios-2), the brightness of aircraft also changes with their height.
