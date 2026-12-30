---
format_id: scenario-terrain
title: Terrain data in maps
summary: How a map file stores its ground, overlays, terrain objects, smudges, cell tags and tunnels.
kind: file
filenames:
  - "*.MAP"
  - "*.MPR"
source_files:
  - code/display.cpp
  - code/map.cpp
  - code/ini.cpp
  - code/lcwpipe.cpp
  - code/lcwstraw.cpp
  - code/lzopipe.cpp
  - code/lzostraw.cpp
  - code/overlay.cpp
  - code/session.cpp
  - code/smudge.cpp
  - code/terrain.cpp
  - code/tube.cpp
related:
  - type: format
    id: ini-syntax
  - type: system
    id: mission-settings
  - type: system
    id: terrain
---

A map file is an [INI file](/formats/ini-syntax/). The ground and the overlays are stored in it as Base64 text, and everything else on the terrain as normal lines. Map editors write these sections, and the game reads them when it loads the map:

| Section | Content |
| --- | --- |
| `[IsoMapPack5]` | Tile, height and ice growth of each cell |
| `[OverlayPack]`, `[OverlayDataPack]` | Overlays, such as Tiberium, walls and low bridges |
| `[Terrain]` | Terrain objects, such as trees |
| `[Smudge]` | Craters and scorch marks |
| `[CellTags]` | Tags on cells |
| `[Tubes]` | Tunnels |

A new map needs [`NewINIFormat=4`](/keys/newiniformat/) in `[Basic]`. The cell coordinates X and Y go from 0 to 511. Which cells belong to the map depends on its [size](/systems/mission-settings/#map-area). With a width W and a height H, these are the cells for which all of this is true:

```text
X + Y > W
X - Y < W
Y - X < W
X + Y <= W + 2 × H
```

## Writing the ground

To write `[IsoMapPack5]`:

1. Write a [record](#cell-records) of 11 bytes for every cell of the map.
2. Add 4 zero bytes as the end of the list.
3. Split the data into blocks of at most 8 KiB (8,192 bytes).
4. Compress each block with LZO1X, and write its [block header](#blocks) in front of it.
5. Encode all blocks together as Base64.
6. Split the text into lines of at most 127 characters, and number them.

The result looks like this, here with shortened lines:

```ini title="map file"
[IsoMapPack5]
1=ZQMAIFgBKAAAAAAAAAAA...
2=AFkBKAAAAAAAAAAAAABa...
```

The game reads the lines in the order of the file and ignores the numbers, but each number must be different. Longer lines are cut off, which damages the data.

A small example without compression is possible with the older `[IsoMapPack3]`. It contains one cell, X 80 and Y 80, with tile 0, sub-tile 0 and height 0, and the end of the list:

```text
50 00  50 00  00 00 00 00  00  00  00 00 00 00
```

As Base64, this is:

```ini title="map file"
[IsoMapPack3]
1=UABQAAAAAAAAAAAAAAA=
```

## Terrain sections

Every version of the format has its own section:

| Section | Compression | Content |
| --- | --- | --- |
| `[IsoMapPack]` | LCW | Tile, sub-tile and height for a grid of 128 × 128 cells |
| `[IsoMapPack2]` | LCW | Cell records without ice growth |
| `[IsoMapPack3]` | None | Cell records without ice growth |
| `[IsoMapPack4]` | LZO | Cell records without ice growth |
| `[IsoMapPack5]` | LZO | Cell records with ice growth |

The game reads all sections that are in the map, in this order. If several contain the same cell, the last one counts. New maps should only have `[IsoMapPack5]`.

Cells that are in none of the sections get the ground from [`Fill`](/keys/fill/) and the height from [`Level`](/keys/level/#scope-scenarios).

### Cell records

`[IsoMapPack2]` to `[IsoMapPack5]` contain a list of records, one for each cell. All numbers are little-endian:

| Field | Size | Content |
| --- | --- | --- |
| X | 2 bytes | Coordinate of the cell |
| Y | 2 bytes | Coordinate of the cell |
| Tile | 4 bytes | Number of the tile in the [theater](/systems/theaters/), counted from 0, or 65535 for clear ground |
| Sub-tile | 1 byte | Number of the cell inside the tile, counted from 0 |
| Height | 1 byte, signed | Height level |
| Ice growth | 1 byte | 1 if [ice can grow](/systems/terrain/#ice-growth) on the cell, otherwise 0. Only in `[IsoMapPack5]` |

The list ends with a record that only consists of X 0 and Y 0. Cell 0,0 can't have a record because of this. Some map editors leave out this end. The game also accepts a list that stops after a complete record.

The game skips records of cells outside the map.

### The first version

`[IsoMapPack]` contains no coordinates. It has three parts with 16,384 entries each, one for each cell of a grid of 128 × 128 cells:

1. all tiles, 2 bytes each
2. all sub-tiles, 1 byte each
3. all heights, 1 byte each

In each part, the cells are sorted by Y, and by X within the same Y.

### Blocks

The compressed sections consist of blocks. Each block starts with this header:

| Field | Size | Content |
| --- | --- | --- |
| Compressed size | 2 bytes | Size of the data after this header |
| Uncompressed size | 2 bytes | Size of the data after decompression |

These limits apply to the blocks and to the whole section. The size of a section is counted after Base64 decoding and before decompression:

| Section | Uncompressed block | Compressed block | Whole section |
| --- | --- | --- | --- |
| `[IsoMapPack]`, `[IsoMapPack2]` | 8 KiB | 10,308 bytes | 512,000 bytes |
| `[IsoMapPack3]` | no blocks | no blocks | 512,000 bytes |
| `[IsoMapPack4]` | 16 KiB | 65,535 bytes | 512,000 bytes |
| `[IsoMapPack5]` | 16 KiB | 65,535 bytes | 5,784,964 bytes |

When you write `[IsoMapPack5]`, don't put more than 8 KiB of uncompressed data into a block. Then even the largest map stays below the limit for the whole section.

## Damaged terrain

The map normally doesn't load if `[IsoMapPack4]` or `[IsoMapPack5]` is damaged. The game shows an error message, and the [debug log](/using/debug-logging/) says:

```text
Scenario <name>: the terrain data in [<section>] is damaged.
```

This happens when:

- a block can't be decompressed, or its size differs from the header
- the uncompressed size of a block is above 16 KiB
- the section ends inside a block
- the data ends inside the coordinates of a cell. If it ends in a later field of the record, the map loads, but this cell can be wrong
- `[IsoMapPack5]` is larger than its limit

`[IsoMapPack4]` is cut off at its limit. If this is inside a block, the section is damaged. If it is between two blocks, the cells after it are missing.

The three older sections never stop the map from loading, and are also cut off at their limit. In `[IsoMapPack]` and `[IsoMapPack2]`, the game stops at the first block that is above a limit, has a size of 0 or isn't complete. The remaining cells don't change, with these exceptions, which become clear ground:

- in `[IsoMapPack]`, every cell whose tile is missing
- in `[IsoMapPack2]` and `[IsoMapPack3]`, a cell whose record ends between the coordinates and the tile

## Overlay packs

`[OverlayPack]` contains the type of the overlay in each cell, and `[OverlayDataPack]` its state, such as the growth of Tiberium, the damage of a wall or the part of a bridge.

Both have one byte for each cell of a grid of 512 × 512 cells, sorted by Y, and by X within the same Y. The data is compressed with LCW in the same [blocks](#blocks) as `[IsoMapPack2]`, and then encoded as Base64 in lines of at most 127 characters.

| Section | Byte | Limit after Base64 decoding |
| --- | --- | --- |
| `[OverlayPack]` | Position of the type in [`[OverlayTypes]`](/formats/rules-registries/), counted from 0, or 255 for no overlay | 512,000 bytes |
| `[OverlayDataPack]` | Frame of the overlay artwork | 256,000 bytes |

- Data above the limit is cut off.
- The game skips cells outside the map. It also skips overlays without artwork unless they have a [`CellAnim`](/keys/cellanim/).
- The game removes Tiberium from steep slopes.
- If `[OverlayPack]` ends early, the remaining cells have no overlay. If `[OverlayDataPack]` ends early, the remaining overlays use frame 0.
- With a [`NewINIFormat`](/keys/newiniformat/) below 2, the game ignores both sections.

The position in `[OverlayTypes]` is the order of the entries, not the number in front of them. If the order of the list changes, existing maps show the wrong overlays.

## Terrain objects

```ini title="map file"
[Terrain]
69081=TREE12
```

| Field | In the example | Content |
| --- | --- | --- |
| Cell number | `69081` | Y × 1000 + X, here X 81 and Y 69 |
| Type | `TREE12` | ID of a [terrain object](/systems/terrain/#terrain-objects) |

With a [`NewINIFormat`](/keys/newiniformat/) below 4, the cell number is Y × 128 + X.

## Smudges

```ini title="map file"
[Smudge]
0=CRATER01,85,72,0
```

| Field | In the example | Content |
| --- | --- | --- |
| Number | `0` | Any number, different for each line |
| Type | `CRATER01` | ID of a [smudge](/systems/terrain/#smudges) |
| X | `85` | Coordinate of the cell |
| Y | `72` | Coordinate of the cell. If it is missing, the game crashes |
| Skip | `0` | Always `0`, or missing. With another number, the game skips the line |

## Cell tags

```ini title="map file"
[CellTags]
49078=09C076C0
```

| Field | In the example | Content |
| --- | --- | --- |
| Cell number | `49078` | Y × 1000 + X, here X 78 and Y 49 |
| Tag | `09C076C0` | ID of a [tag](/formats/scenario-triggers/#tags) |

A cell can only have one tag. With a [`NewINIFormat`](/keys/newiniformat/) below 4, the cell number is Y × 128 + X.

## Tunnels

A tunnel needs two lines, one for each direction:

```ini title="map file"
[Tubes]
0=43,71,2,47,71,2,2,2,2,-1
1=47,71,6,43,71,6,6,6,6,-1
```

| Field | In the first line | Content |
| --- | --- | --- |
| Number | `0` | Any number, different for each line |
| Entrance X, Y | `43,71` | Cell where units enter |
| Entrance direction | `2` | Direction in which units enter |
| Exit X, Y | `47,71` | Cell where units come out |
| Path | `2,2,2,2` | One direction for each step from the entrance to the exit |
| End | `-1` | Always write `-1` |

A direction is a number from `0` to `7`, clockwise: `0` is north, `2` east, `4` south and `6` west. North is a step to a lower Y, and east a step to a higher X.

Always write both lines, or the game can crash. The tile at the entrance needs the [land type](/systems/terrain/#land-types) `Tunnel`. The game skips a line if it has no path or if any direction in the path is outside the range `0` to `7`.
