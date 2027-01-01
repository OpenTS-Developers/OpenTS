---
format_id: vxl-hva
title: VXL and HVA models
summary: "The two files of a voxel model: the .VXL with its voxels, and the .HVA that places and animates its layers."
kind: binary
extensions:
  - .VXL
  - .HVA
role: model
related:
  - { type: format, id: mix }
  - { type: format, id: save-games }
source_files:
  - code/objtype.cpp
  - code/builtype.cpp
  - code/techtype.cpp
  - code/unit.cpp
  - code/vanimtype.cpp
  - code/voxel.hh
  - code/voxlib.cpp
  - code/motlib.cpp
---

A voxel model consists of two files with the same name. The `.VXL` contains the voxels, divided into one or more layers. The `.HVA` contains the position and rotation of each layer in every frame. Models for units, buildings and projectiles need both.

A vehicle can have [separate models for its turret and barrel](/systems/unit-artwork/), and so can a [building](/systems/building-turrets/). Each of them is another pair of files.

All numbers are little-endian, and floats have 32 bits. Layers, records, frames and voxels are counted from `0`.

## VXL file

| Part | Size in bytes |
| --- | --- |
| [Header](#header) | 32 |
| [Palettes](#palettes) | 770 × number of palettes |
| [Layer headers](#layer-headers) | 28 × number of layers |
| [Body](#body) | Body size from the header |
| [Layer records](#layer-records) | 92 × number of records |

The parts follow each other without gaps.

### Header

| Offset | Type | Content |
| --- | --- | --- |
| 0 | 16 bytes | Name, not used by the game. Files made by Westwood have `Voxel Animation` here. |
| 16 | Unsigned 32-bit | Number of palettes, normally `1` |
| 20 | Signed 32-bit | Number of layers, 1 to 64 |
| 24 | Signed 32-bit | Number of layer records, normally the same as the number of layers |
| 28 | Signed 32-bit | Body size in bytes |

### Palettes

| Offset | Type | Content |
| --- | --- | --- |
| 0 | Unsigned byte | First remap color |
| 1 | Unsigned byte | Last remap color |
| 2 | 768 bytes | 256 colors, each with red, green and blue |

The game skips the palettes, so they don't change [the colors of the model](#colors-and-lighting). But their number in the header has to be right, or everything after them is read from the wrong place.

### Layer headers

| Offset | Type | Content |
| --- | --- | --- |
| 0 | 16 bytes | Name of the layer, not used by the game |
| 16 | Signed 32-bit | Number of the layer's first record, normally the number of the layer itself |
| 20 | Signed 32-bit | Not used |
| 24 | Unsigned byte | Not used |
| 25 | 3 bytes | Padding |

A layer can have several records in the file, but the game only uses the first one.

### Body

The body contains three blocks for each layer: the start table, the end table and the voxel data. The [layer record](#layer-records) says where each block starts.

Voxels are stored in columns from bottom to top. Both tables have one unsigned 32-bit number for every column, X size × Y size in total. The number for the column at `x`,`y` is entry number:

```text
entry = x + y × X size
```

- The **start table** has the offset of the first byte of the column, counted from the start of the layer's voxel data.
- The **end table** has the offset of the last byte of the column, counted from the same place. The game uses it to read columns backward, and for the shadow.
- A column without any voxels has `0xFFFFFFFF` in both tables and no voxel data.

A column consists of one or more runs:

| Bytes | Content |
| --- | --- |
| 1 | Number of empty voxels to skip |
| 1 | Number of voxels that follow, can be `0` |
| 2 for each voxel | Color, then normal. With [normal table](#colors-and-lighting) `0`, there is only the color, so 1 byte for each voxel |
| 1 | Number of voxels again, for reading backward |

The skipped and the stored voxels of all runs have to add up to the Z size of the layer. If there are empty voxels at the top, end the column with a run that skips them and has 0 voxels. If the sum is wrong, the game reads on in other memory.

This example in hexadecimal is a column in a layer with a Z size of 10. It has 3 empty voxels, 2 voxels with color 17 (`11`) and normal 4, and 5 empty voxels above them:

```text
03 02  11 04  11 04  02     skip 3, 2 voxels, 2 again
05 00  00                   skip 5, 0 voxels, 0 again
```

If these 10 bytes start at offset 40 of the voxel data, the start table has `40` for this column, and the end table has `49`.

### Layer records

| Offset | Type | Content |
| --- | --- | --- |
| 0 | Signed 32-bit | Offset of the start table from the start of the body |
| 4 | Signed 32-bit | Offset of the end table from the start of the body |
| 8 | Signed 32-bit | Offset of the voxel data from the start of the body |
| 12 | Float | [Scale for the `.HVA`](#hva-file), normally 1/12 (`0.083333`) |
| 16 | 12 floats | Matrix, 3 rows of 4 numbers. Not used: the game takes the matrix from the `.HVA`. |
| 64 | 3 floats | X, Y and Z of the lower corner of the layer's box |
| 76 | 3 floats | X, Y and Z of the upper corner |
| 88 | 3 unsigned bytes | X, Y and Z sizes in voxels, each 1 to 255 |
| 91 | Unsigned byte | [Normal table](#colors-and-lighting), `0` to `4` |

The box sets how large the layer is drawn: its voxels are stretched to fill it. X points to the front of the model, Y to the left and Z up. A unit of the box is about 8 leptons. For a vehicle or aircraft, the point 0,0,0 is the center of the unit at the bottom, and a turret turns around it.

## Colors and lighting

The color of a voxel is a number in the palette that the game uses for the model. For units, this is the unit palette of the theater, with the remap colors in 16 to 31. Before that, the game looks up a brighter or darker color for each lit voxel in `VOXELS.VPL`.

The normal of a voxel is the direction that its surface faces, as a number in one of four tables. They are in `code/voxlib.cpp`, as `VoxelNormals1` to `VoxelNormals4`:

| Normal table | Normals |
| --- | --- |
| `0` | None. The layer isn't lit and shows the plain colors of its voxels. |
| `1` | 0 to 15 |
| `2` | 0 to 35 |
| `3` | 0 to 63 |
| `4` | 0 to 244 |

With all four tables, the normals 253 to 255 always have medium brightness, regardless of the light. Don't use the numbers between the end of the table and 253: their brightness depends on what the game has drawn before.

**Use the same normal table for all layers.** The game lights the whole model with the table of the first layer. If that is `0`, layers with another table are lit like some other model. If it is above `4`, the game reads other memory and can crash.

## HVA file

| Offset | Type | Content |
| --- | --- | --- |
| 0 | 16 bytes | Name, not used by the game |
| 16 | Signed 32-bit | Number of frames, at least 1 |
| 20 | Signed 32-bit | Number of layers |
| 24 | 16 bytes for each layer | Names of the layers, not used by the game |
| 24 + 16 × layers | 48 bytes for each matrix | One matrix for each layer in each frame |

The matrices of frame 0 come first, one for each layer, then the matrices of frame 1, and so on:

```text
offset = 24 + 16 × layers + 48 × (frame × layers + layer)
```

A matrix has 12 floats: 3 rows of 4 numbers, one row after the other. The first three numbers of each row are the rotation. The fourth one is the position on X in the first row, on Y in the second and on Z in the third. This matrix places the box of its layer without rotating it:

```text
1  0  0  X
0  1  0  Y
0  0  1  Z
```

The game multiplies the position by the scale of the first layer in the `.VXL`. With a scale of 1/12, a position of `12` moves the layer by one unit of the box. The rotation isn't scaled.

The matrices are in the same order as the layers in the `.VXL`. The names of the layers aren't compared. The `.HVA` needs at least as many layers as the `.VXL`, or the remaining layers are drawn in a wrong or random place.

After the last frame, the animation starts again with the first one. Only vehicles play it: all other models always show frame 0.

## Limits

- A model can have up to 64 layers. The game doesn't check this and can crash with more.
- A model shouldn't be larger than 248 × 248 pixels on the screen, from any direction. Larger ones aren't drawn correctly.
- If a vehicle has a voxel turret or barrel, everything more than 80 pixels away from its center is cut off, to the left and right as well as above and below.
- The body of a vehicle can have up to 32 frames. With more, the vehicle can be drawn in the wrong direction.

## Wrong files

The game checks whether a file ends too early, but not whether its content is right. If one file of a pair is missing or too short and the other is fine, the result depends on what the model is used for:

| Wrong file | Vehicle or aircraft with [`Voxel=yes`](/keys/voxel/) | Voxel turret or barrel of a building | Voxel barrel of an SHP vehicle |
| --- | --- | --- | --- |
| `.VXL` missing | Invisible, or drawn without its turret or barrel | Turret or barrel isn't drawn, see below | Barrel isn't drawn |
| `.HVA` missing | Invisible | Crash when it is drawn | Crash when it is drawn |
| `.HVA` too short | Invisible | Crash when it is drawn | Crash while loading |
| `.VXL` too short | Crash while loading | Crash while loading | Barrel isn't drawn |

A vehicle is also completely invisible if the wrong `.HVA` belongs to its turret or barrel.

If a building has [`BarrelAnimIsVoxel=yes`](/keys/barrelanimisvoxel/) without [`TurretAnimIsVoxel=yes`](/keys/turretanimisvoxel/), a missing `.VXL` crashes the game when the barrel is drawn.

A projectile with `Voxel=yes` crashes the game as soon as it is drawn if one of its files is missing or its `.HVA` is too short. If its `.VXL` is too short, the game already crashes while loading.

Other mistakes to avoid:

- An `.HVA` with 0 frames crashes the game when the model is drawn.
- A `.VXL` without layers makes the game read other memory, which can crash it.
- If a file is empty or ends within its header, the numbers of layers and frames are random. The game can crash while loading it, or the model is invisible.
