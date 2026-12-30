---
key: Fill
summary: "Ground of all cells that are missing in the terrain data: clear ground or water."
section: mission-settings#map-area
see_also: [Size, Level, Theater]
when_omitted:
  kind: value
  value: "Clear"
---

Maps from an editor normally contain all cells, so `Fill` has no effect on them.

Don't rely on it for a finished map: some cells can get the wrong tile, depending on the theater of the map that was played before. Store every cell in the [terrain data](/formats/scenario-terrain/) instead.
