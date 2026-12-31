---
key: Wall
scope: overlaytype
label: Overlays
summary: Makes the overlay a wall, which connects to its neighbors, blocks units, and can be damaged and sold.
section: walls-and-gates#walls
when_omitted:
  kind: value
  value: "no"
---

If only the building has `Wall=yes`, it turns into an overlay that has no connections, doesn't fill gaps, and can't be sold or damaged like a wall.

A wall blocks all ground units that can't crush it, regardless of its [`Land`](/keys/land/).
