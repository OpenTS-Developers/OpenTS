---
key: RequiredForRMG
summary: Loads the tiles of this set at the start of a random map.
section: theaters#random-maps
see_also: [AllowToPlace, TilesInSet]
when_omitted:
  kind: value
  value: "no"
---

Without it, most tiles are loaded when the generator first uses them. But the decorations of [`SwampTile`](/keys/swamptile/) can be missing, so that set needs `RequiredForRMG=yes`.
