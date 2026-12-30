---
key: BuildableOver
summary: Allows buildings on cells with this overlay.
section: base-adjacency#ground
see_also: [Buildable, Land, Wall]
when_omitted:
  kind: value
  value: "no"
---

The land type of the cell still needs [`Buildable=yes`](/keys/buildable/). That is normally the [`Land`](/keys/land/) of the overlay, not the ground below it. Overlays without `Land` count as `Clear`, so buildings can be placed on them even on rock or water. To use the land type of the ground instead, set [`NoUseTileLandType=no`](/keys/nousetilelandtype/). This doesn't work with `Land=Wall` and `Land=Railroad`. Tiberium overlays normally have the land type `Tiberium` either way.

The overlay stays below the building and is normally there again when the building is gone. Normally, only [pavement](/systems/base-adjacency/#pavement) and walls remove it.

`BuildableOver` has no effect on overlays with [`Wall=yes`](/keys/wall/#scope-overlaytype).
