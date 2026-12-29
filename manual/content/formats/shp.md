---
format_id: shp
title: SHP images
summary: How an SHP file stores the frames of units, buildings, animations and interface graphics.
kind: binary
extensions:
  - .SHP
role: image
source_files:
  - code/shapeset.h
  - code/objtype.cpp
  - code/builtype.cpp
---

An SHP file contains one or more frames of the same size. Units and buildings without a voxel model, animations, overlays, trees, cameos, cursors and most interface graphics are SHP files. An SHP vehicle or infantry unit also needs [settings in `art.ini`](/systems/unit-artwork/) that say what each frame is for. Most SHP files only work in a [cached archive](/formats/mix/#caching).

A file has three parts:

| Offset | Size in bytes | Content |
| --- | --- | --- |
| 0 | 8 | [Header](#header) |
| 8 | 24 × number of frames | One [frame record](#frame-records) for each frame |
| | | The [pixels](#pixels) of the frames |

All numbers are little-endian. Frames are counted from `0`.

## Header

| Offset | Type | Content |
| --- | --- | --- |
| 0 | Signed 16-bit | Not used by the game, normally `0` |
| 2 | Signed 16-bit | Width of a whole frame in pixels |
| 4 | Signed 16-bit | Height of a whole frame in pixels |
| 6 | Signed 16-bit | Number of frames, up to 32767 |

The game positions a frame by the size of the whole frame. For units, buildings and animations, the point at half the width and half the height, both rounded down, is the center.

## Frame records

A file doesn't have to store the transparent border of a frame. The record says which rectangle of the whole frame is stored:

| Offset | Type | Content |
| --- | --- | --- |
| 0 | Signed 16-bit | X position of the stored rectangle in the whole frame, from the left |
| 2 | Signed 16-bit | Y position, from the top |
| 4 | Signed 16-bit | Width of the stored rectangle |
| 6 | Signed 16-bit | Height of the stored rectangle |
| 8 | 16 bits | Flags: `1` for a frame with transparent pixels, `2` for compressed pixels. The game ignores `1`. |
| 10 | Signed 16-bit | Size of the pixel data, not used by the game, normally `0` |
| 12 | 3 bytes | Red, green and blue of the [radar color](#radar-color) |
| 15 | 5 bytes | Not used, normally `0` |
| 20 | Signed 32-bit | Offset of the pixels from the start of the file, or `0` for an empty frame |

In an empty frame, set the width and height to `0` too. Otherwise the game draws random pixels or crashes.

## Pixels

Each pixel is the number of a color in a palette. Color `0` is transparent. The palette isn't in the file: it depends on what the SHP is used for. On units and most buildings, colors 16 to 31 are the remap colors, which are replaced by the owner's color.

**Without flag `2`,** the data has one byte for each pixel of the stored rectangle, row by row from the top, without padding.

**With flag `2`,** which doesn't work for the mouse cursors and for the images in [`AlphaImage`](/keys/alphaimage/) and [`SpecialZOverlay`](/keys/specialzoverlay/), the data has one block for each row of the rectangle, from the top and without gaps:

| Bytes | Content |
| --- | --- |
| 2 | Size of the block in bytes, including these two. Unsigned 16-bit. The game uses it to find the next row. |
| 1 | `1` to `255`: one pixel with this color |
| 2 | `0`, then the number of transparent pixels that follow, up to 255 |

The last two rows of the table repeat in any order until the row is complete. Transparent pixels at the end of a row have to be stored too. Their number can be too high, because the game stops at the width of the rectangle. But a row that is too short makes the game read on in the next one.

## Shadows

In the SHP of a unit, building, overlay or terrain object such as a tree, the second half of the frames are the shadows. In a file with 20 frames, frame 10 is the shadow of frame 0, frame 11 the shadow of frame 1, and so on. If the file has no shadows, the game uses other frames of the file as shadows, and Tiberium is invisible in its later stages.

Every pixel of a shadow frame darkens the ground, unless it is transparent. The color doesn't matter.

## Radar color

The radar shows overlays, Tiberium and terrain objects in the color from the frame record. Overlays use the radar color of the visible frame, and terrain objects use the radar color of frame `0`. The game doesn't calculate it from the pixels, so a tool has to write it.

- For Tiberium with a [`CellAnim`](/keys/cellanim/), the radar uses the color in the SHP of the animation.
- For the overlays 127 to 138 and 147 to 158 in `[OverlayTypes]`, counted from `0`, the radar swaps green and blue. Store red, blue, green there to get the right color. The color of a `CellAnim` isn't swapped.

## Example

This file of 45 bytes has a single compressed frame of 6 × 4 pixels. Only a rectangle of 4 × 2 pixels is stored, at the position 1,1. Pixels are transparent or have color 5:

```text
whole frame   stored rectangle
. . . . . .
. . . 5 5 .   . . 5 5
. 5 5 5 . .   5 5 5 .
. . . . . .
```

The bytes in hexadecimal, with decimal offsets:

```text
offset  bytes
 0      00 00  06 00  04 00  01 00    header: 6 x 4 pixels, 1 frame
 8      01 00  01 00                  position 1,1
12      04 00  02 00                  4 x 2 pixels
16      03 00  00 00                  flags 1 + 2, size not used
20      FF 80 00                      radar color 255,128,0
23      00 00 00 00 00                not used
28      20 00 00 00                   pixels start at offset 32
32      06 00  00 02  05  05          6 bytes: 2 transparent, 2 pixels
38      07 00  05  05  05  00 01      7 bytes: 3 pixels, 1 transparent
```

## Wrong files

The game doesn't check an SHP file. If it needs a frame with a number that is too high for the file, that frame is invisible. A wrong offset, a wrong size of the rectangle or a wrong row makes the game read other memory, which shows random pixels or crashes the game.
