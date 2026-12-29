---
format_id: theater-control
title: Theater control files
summary: The file with the tile sets of a theater, the names of its tile files, and the animations on tiles.
kind: file
filenames:
  - "<Theater root>.INI"
key_scopes:
  - file: theater control file
source_files:
  - code/isotype.cpp
  - code/_theater.cpp
  - code/theater.h
---

Each [theater](/systems/theaters/) has a control file that lists its tile sets. Its name is the [`Root`](/keys/root/) of the theater with the extension `.ini`, such as `temperat.ini` for temperate. It can be a loose file or in any archive, and the game reads it again for every map.

```ini title="desert.ini"
[General]
ClearTile=0             ; [TileSet0000]
WaterSet=1              ; [TileSet0001]
; the other special tile sets

[TileSet0000]
SetName=Clear
FileName=CLEAR          ; CLEAR01.DES
TilesInSet=1
Morphable=yes
AllowTiberium=yes

[TileSet0001]
SetName=Water
FileName=WATER          ; WATER01.DES to WATER14.DES
TilesInSet=14
```

`[General]` contains the numbers of the [special tile sets](/systems/theaters/#special-tile-sets) and the [positions of bridge tiles](/systems/theaters/#bridges), and each [tile set](/systems/theaters/#tile-sets) has a section of its own.

:::caution
Number the tile sets from `0000` without gaps. The game stops at the first number that has no section or no [`TilesInSet`](/keys/tilesinset/), and ignores all tile sets after it.
:::

## Tile files

The name of a tile file consists of the [`FileName`](/keys/filename/) of the set, the number of the tile with two digits, and the [`Suffix`](/keys/suffix/#scope-theater) of the theater as the extension: `CLEAR01.DES`. The numbers start at `01`. From the 100th tile on, they have three digits.

If this file is missing, the game looks for one with the extension from [`MMSuffix`](/keys/mmsuffix/), unless the set has [`NonMarbleMadness=0`](/keys/nonmarblemadness/). If there is none either, the tile still has its number, but don't use it on a map, or the game can crash.

### Variants

So that large areas don't look the same everywhere, a tile can have variants. Their files have a letter after the number, such as `CLEAR01A.DES` and `CLEAR01B.DES`. The letters start at `A` and can't have gaps. Only those up to `G` are used. The game spreads the variants over the ground automatically. They don't count in `TilesInSet`.

For the ends of high bridges, `A` is the damaged version. It is used in the cells that are marked in the tile file as having one.

### Land types

A tile file has a number for the terrain of each cell, which determines the [land type](/reference/enums/land-type/):

| Number | Land type |
| --- | --- |
| `0`, `13` | `Clear` |
| `1` to `4` | `Ice` |
| `5` | `Tunnel` |
| `6` | `Railroad` |
| `7`, `8`, `15` | `Rock` |
| `9` | `Water` |
| `10` | `Beach` |
| `11`, `12` | `Road` |
| `14` | `Rough` |

## Tile animations

Tiles can have an animation, such as the falling water of a waterfall. It is set in a section with the [`SetName`](/keys/setname/) of the tile set:

```ini title="desert.ini"
[TileSet0002]
SetName=Falls
FileName=FALLS
TilesInSet=4

[Falls]                 ; the SetName, with the same upper and lower case
Tile01Anim=DESFALL      ; example animation for FALLS01.DES
Tile01AttachesTo=2      ; the third cell of the tile
```

| Setting | Type | What to enter |
| --- | --- | --- |
| `Tile01Anim` | `AnimType` | The animation for the first tile of the set. The second tile has `Tile02Anim`, and so on. |
| `Tile01AttachesTo` | integer | The cell of the tile where the animation plays, required. The cells are counted from `0`, row by row. Choose one that isn't empty in the tile file. |
| `Tile01XOffset`, `Tile01YOffset` | integer | Moves the animation by this many pixels, default `0`. |
| `Tile01ZAdjust` | integer | Moves the animation to the front with a negative number, and to the back with a positive one. The default is `0`. |

Variants use the animation of their tile.
