---
key: MMSuffix
scope: theater
label: Theaters
summary: File extension of the marble madness tiles of this theater, without the dot.
section: theaters#new-theaters
see_also: [Suffix, NonMarbleMadness]
when_omitted:
  kind: context-dependent
  note: "`MMT` for `TEMPERATE`, `MMS` for `SNOW`, and empty for all others."
---

If the normal file of a tile is missing, the game uses the one with this extension. Without `MMSuffix`, or if the tile set has [`NonMarbleMadness=0`](/keys/nonmarblemadness/), it doesn't look for another file.

It can have up to 8 characters.
