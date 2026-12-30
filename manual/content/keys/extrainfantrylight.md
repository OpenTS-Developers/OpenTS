---
key: ExtraInfantryLight
summary: Makes all infantry brighter than the ground, as a fraction of normal brightness.
section: lighting#unit-brightness
see_also: [ExtraUnitLight, ExtraAircraftLight]
when_omitted:
  kind: value
  value: "0"
---

A negative value makes it darker.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section `[AudioVisual]`, or it loses its decimals: `.2` becomes `0`.
