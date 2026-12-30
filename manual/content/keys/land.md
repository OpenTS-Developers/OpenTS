---
key: Land
summary: Land type of the cells with this overlay.
section: terrain#overlays
see_also: ["NoUseTileLandType", "Tiberium", "CliffBackImpassability"]
when_omitted:
  kind: value
  value: Clear
---

The list of all [land types](/reference/enums/land-type/) explains the values.

With `Tiberium=yes`, `Clear` becomes `Tiberium`, so you don't have to set `Land` on Tiberium.

`Land=Wall` doesn't make the overlay a wall: that is [`Wall=yes`](/keys/wall/#scope-overlaytype).
