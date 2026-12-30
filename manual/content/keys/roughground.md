---
key: RoughGround
summary: Tile set with decorations for the ground of random maps.
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The random map generator picks one of the 10 tiles at random. It uses them for all biomes except temperate, so both original theaters need the set. Without it, random maps can crash the game.

Plain rough ground is set with [`RoughTile`](/keys/roughtile/).
