---
title: Theaters
summary: "How to add a theater or new tiles, and which tile sets the game needs for water, bridges, slopes and other terrain."
category: maps-scenarios
keys:
  - AllowBurrowing
  - AllowTiberium
  - BlueMoldTile
  - BridgeBottomLeft1
  - BridgeBottomLeft2
  - BridgeBottomRight1
  - BridgeBottomRight2
  - BridgeMiddle1
  - BridgeMiddle2
  - BridgeSet
  - BridgeTopLeft1
  - BridgeTopLeft2
  - BridgeTopRight1
  - BridgeTopRight2
  - ClearTile
  - ClearToBlueMoldLat
  - ClearToCrystalLat
  - ClearToGreenLat
  - ClearToPaveLat
  - ClearToRoughLat
  - ClearToSandLat
  - CliffRamps
  - CliffSet
  - CrystalCliff
  - CrystalTile
  - DestroyableCliffs
  - DirtRoadCurve
  - DirtRoadJunction
  - DirtTrackTunnels
  - DirtTunnels
  - FileName
  - GreenTile
  - HighRadarBrightness
  - Ice1Set
  - Ice2Set
  - Ice3Set
  - IceShoreSet
  - ImageLetter
  - IsArctic
  - IsIceGrowthEnabled
  - IsoRoot
  - LastTilesInSet
  - LowRadarBrightness
  - Medians
  - MiscPaveTile
  - MMRampBase
  - MMSuffix
  - Morphable
  - NonMarbleMadness
  - PavedRoadEnds
  - PavedRoads
  - PaveTile
  - RampBase
  - RampSmooth
  - RequiredForRMG
  - Rocks
  - Root
  - RoughGround
  - RoughTile
  - SandTile
  - SetName
  - ShadowCaster
  - ShadowTiles
  - ShorePieces
  - SlopeSetPieces
  - SlopeSetPieces2
  - Suffix
  - SwampTile
  - TilesInSet
  - TrackTunnels
  - TrainBridgeSet
  - Tunnels
  - WaterCaves
  - WaterCliffs
  - WaterfallEast
  - WaterfallNorth
  - WaterfallSouth
  - WaterfallWest
  - WaterSet
  - WaterToSwampLat
related:
  - type: format
    id: theater-control
  - type: format
    id: rules-registries
  - type: format
    id: mix
  - type: system
    id: unit-artwork
  - type: system
    id: terrain
  - type: system
    id: map-generation
---

The theater of a map determines what the ground looks like, which tiles the map can use, and which artwork trees, buildings and other things have. The original theaters are `TEMPERATE` and `SNOW`. A map selects its theater with [`Theater`](/keys/theater/#scope-scenarios).

## New theaters

Enter the theater in the [`[Theaters]` list](/formats/rules-registries/#theaters) and add a section with its name:

```ini title="rules.ini"
[SOMETHEATER]           ; upper and lower case as in the list
Root=                   ; filename, no extension, default is SOMETHEATER
IsoRoot=                ; filename, no extension, default is SOMETHEATER
Suffix=                 ; file extension without the dot, required
MMSuffix=               ; file extension without the dot, marble madness tiles
ImageLetter=            ; one letter, for artwork with NewTheater=yes
```

These settings are parts of file names. A theater with `Root=DESERT` and `Suffix=DES`, for example, has the control file `desert.ini` and the unit palette `UNITDES.PAL`. `Root` and `IsoRoot` can have up to 16 characters, `Suffix` and `MMSuffix` up to 8.

A theater needs at least the control file, three palettes and the tiles. If you want its artwork to look different from that of the other theaters, also make new files for trees, buildings and so on.

### Files

| File | Contents | Place |
| --- | --- | --- |
| `<Root>.ini` | [Control file](/formats/theater-control/) with the tile sets | anywhere |
| `<Root>.PAL` | General palette | cached archive |
| `ISO<Suffix>.PAL` | Theater palette, for the ground | anywhere |
| `UNIT<Suffix>.PAL` | Unit palette | cached archive |
| `CLEAR01.<Suffix>` and so on | Tiles | anywhere |
| `TREE01.<Suffix>` and so on | Trees and everything else with [`Theater=yes`](/systems/unit-artwork/#theaters) | cached archive |
| `VEINHOLE.<Suffix>` | [Veinhole monster](/systems/veins/) | cached archive |
| `SLOP01Z.<Suffix>` to `SLOP04Z.<Suffix>` | Depth of Tiberium and other overlays on slopes | anywhere |

"Anywhere" means any archive or a loose file, which is the easiest way to try something out. The other files normally only work in an archive that the game [caches](/formats/mix/#caching).

A theater can have [three archives](/formats/mix/#theater-archives): `<Root>.MIX`, `<Suffix>.MIX` and `<IsoRoot>.MIX`. The first two are cached. `<IsoRoot>.MIX` isn't, so it is only good for tiles and the other files that can be anywhere.

### Theater variants

A new theater can share the artwork of an existing one. This one uses the artwork of temperate:

```ini title="rules.ini"
[Theaters]
0=TEMPERATE
1=SNOW
2=AUTUMN                ; example theater

[AUTUMN]
IsoRoot=ISOTEMP         ; opens ISOTEMP.MIX
Suffix=TEM              ; opens TEM.MIX, uses ISOTEM.PAL and UNITTEM.PAL
MMSuffix=MMT
ImageLetter=T
```

It still needs its own `autumn.ini` and `AUTUMN.PAL`, which can be copies of `temperat.ini` and `TEMPERAT.PAL`. `TEMPERAT.MIX` isn't opened for this theater, so copy what you need from it into `AUTUMN.MIX`.

### Snow and ice

In a theater with `IsIceGrowthEnabled=yes`, heavy vehicles and some explosions [crack and break ice](/systems/terrain/#ice). It can also freeze again and grow, unless the map has [`IceGrowthEnabled=no`](/keys/icegrowthenabled/).

```ini title="rules.ini"
[SOMETHEATER]
IsIceGrowthEnabled=no   ; boolean, yes: ice can break and grow
IsArctic=no             ; boolean, yes: trees use SnowOccupationBits
```

This ice consists of the tile sets [`Ice1Set`](/keys/ice1set/), [`Ice2Set`](/keys/ice2set/) and [`Ice3Set`](/keys/ice3set/) in the control file.

### Radar brightness

The color of the ground on the radar comes from its tile files. The theater makes it brighter or darker, depending on the height of the ground:

```ini title="rules.ini"
[SOMETHEATER]
LowRadarBrightness=1.0  ; float, for the ground at all heights
HighRadarBrightness=1.6 ; float, additional factor at height level 12
```

`HighRadarBrightness` has no effect at height level `0`. Above that, its effect increases evenly with every level. Trees and Tiberium aren't affected, because they have other radar colors.

## Tile sets

The ground consists of tiles, and the tiles that belong together, such as all shores, form a tile set. The sets of a theater are in its [control file](/formats/theater-control/), numbered from `0000` without gaps:

```ini title="theater control file"
[TileSet0000]           ; always four digits
FileName=TILE           ; filename without the number and the extension
TilesInSet=             ; integer, number of tiles, required
SetName=No Name         ; string, section with animations for the tiles
```

A set with `FileName=SAND` and `TilesInSet=2` has the tiles `SAND01` and `SAND02`, with the `Suffix` of the theater as the extension.

Which units can drive on a tile isn't set here. This depends on the [land type](/formats/theater-control/#land-types) and the slope in the tile file.

### Changing tile sets

Add new tiles as a new set at the end of the control file. A map stores the number of each tile, counted over all sets of the theater. If you insert a set or change the number of tiles in one, all tiles after it get other numbers, and existing maps show the wrong ground. An inserted set also changes the numbers of all later sets, so you have to correct the [special tile sets](/systems/theaters/#special-tile-sets) too.

If you have already changed the number of tiles, the game can correct maps that were made before:

```ini title="theater control file"
[TileSet0000]
TilesInSet=             ; integer, number of tiles now
LastTilesInSet=-1       ; integer, number of tiles before, -1 is off
```

The game then corrects the numbers in every map, including new ones. So only use this if you don't make maps with the new numbers.

### Ground

These settings apply to all tiles of a set:

```ini title="theater control file"
[TileSet0000]
Morphable=no            ; boolean, yes: craters and scorch marks
AllowTiberium=no        ; boolean, yes: Tiberium can spread there
AllowBurrowing=yes      ; boolean, subterranean units can dig there
```

With the defaults, explosions leave no craters or scorch marks on a new set, and Tiberium doesn't spread there. Cliffs, water and roads usually don't need these settings.

### Cliff shadows

Cliffs can cast a shadow on the ground next to them. The game takes it from `C_SHADOW.SHP`, which all theaters share. Both settings are needed:

```ini title="theater control file"
[TileSet0000]
ShadowCaster=no         ; boolean, at most five sets with yes
ShadowTiles=0           ; integer, any number except 0 turns it on
```

The cliffs in the set have to be in the same order as in the original [`CliffSet`](/keys/cliffset/). [Slopes](/keys/shadowcaster/) can have shadows too.

### Marble madness

Marble madness is a simplified view of the ground for map editors. The game can't switch to it, but if the normal file of a tile is missing, it uses the marble madness file with the extension from [`MMSuffix`](/keys/mmsuffix/). You can turn this off for a tile set:

```ini title="theater control file"
[TileSet0000]
NonMarbleMadness=65535  ; integer, 0: never use files with MMSuffix
```

### Random maps

The [random map generator](/systems/map-generation/) only uses the theaters `TEMPERATE` and `SNOW`. If one of them isn't in `[Theaters]`, it uses the first theater in the list instead.

```ini title="theater control file"
[TileSet0000]
RequiredForRMG=no       ; boolean, yes: loads the tiles for random maps
```

[`SwampTile`](/keys/swamptile/) needs it. For the other [special tile sets](/systems/theaters/#special-tile-sets) of random maps, it is optional.

## Special tile sets

For some purposes, the game has to know which tile set to use. This is set in `[General]` of the control file, with the number of the set:

```ini title="theater control file"
[General]
ClearTile=0             ; [TileSet0000]
WaterSet=21             ; [TileSet0021]
```

The game picks a tile by its position in the set. So a set needs its tiles in the same order as in the original theaters, and at least as many as in the tables below. If a set is too short, the game goes on with the tiles of the next set.

The last two columns show whether the setting matters for normal maps and for the [random map generator](/systems/map-generation/). Normal maps can contain the tiles of every set, even without the setting.

Theaters for random maps need everything that matters for the generator. In other theaters, you can leave out:

- everything that doesn't matter for normal maps
- types of ground and roads that the theater doesn't have, together with their transitions
- the ice sets, unless the theater has `IsIceGrowthEnabled=yes`
- tunnels and `DestroyableCliffs`
- `MMRampBase` and `SlopeSetPieces2`, unless a [building changes the ground](/systems/base-adjacency/#pavement) to one of their tiles. The shadows of the slopes in `SlopeSetPieces2` also need the setting.

Set all others, even if no map uses them. Without `ClearTile`, `RampBase` or `RampSmooth`, the game can crash. For most other sets, it uses the first tiles of the theater instead. Without `WaterSet`, for example, it treats clear ground as water, and vehicle transports don't load units there.

### Ground types

| Setting | Tiles | Contents | Normal maps | Random maps |
| --- | --- | --- | --- | --- |
| [`ClearTile`](/keys/cleartile/) | 1 | Clear ground | yes | yes |
| [`RoughTile`](/keys/roughtile/) | 1 | Rough ground | yes | yes |
| [`SandTile`](/keys/sandtile/) | 1 | Sand | yes | in temperate |
| [`GreenTile`](/keys/greentile/) | 1 | Green ground | yes | in temperate |
| [`PaveTile`](/keys/pavetile/) | 16 | Pavement | yes | yes |
| [`CrystalTile`](/keys/crystaltile/) | 1 | Crystal ground | yes | in temperate |
| [`SwampTile`](/keys/swamptile/) | 9 | Swamp, followed by 8 decorations | yes | in temperate |
| [`BlueMoldTile`](/keys/bluemoldtile/) | 1 | Blue mold | yes | in temperate |
| [`RoughGround`](/keys/roughground/) | 10 | Decorations for rough ground | no | yes |
| [`Rocks`](/keys/rocks/) | 1 | Rock ground | no | in snow |

### Transitions

Where two types of ground meet, the game automatically picks the right transition, so maps don't have to contain it. Set the transitions for every type of ground that the theater has.

| Setting | Tiles | Contents | Normal maps | Random maps |
| --- | --- | --- | --- | --- |
| [`ClearToRoughLat`](/keys/cleartoroughlat/) | 16 | Edges of rough ground | yes | yes |
| [`ClearToSandLat`](/keys/cleartosandlat/) | 16 | Edges of sand | yes | in temperate |
| [`ClearToGreenLat`](/keys/cleartogreenlat/) | 16 | Edges of green ground | yes | in temperate |
| [`ClearToPaveLat`](/keys/cleartopavelat/) | 16 | Edges of pavement | yes | yes |
| [`ClearToCrystalLat`](/keys/cleartocrystallat/) | 16 | Edges of crystal ground | yes | in temperate |
| [`WaterToSwampLat`](/keys/watertoswamplat/) | 16 | Edges of swamp | yes | in temperate |
| [`ClearToBlueMoldLat`](/keys/cleartobluemoldlat/) | 16 | Edges of blue mold | yes | in temperate |

The number of the tile depends on the sides where the cell borders on other ground. Start with `1`, and add `1` for north, `2` for east, `4` for south and `8` for west. North is up and to the right on the screen. The 7th tile, for example, has other ground in the east and south. The 1st tile is never used.

### Roads

| Setting | Tiles | Contents | Normal maps | Random maps |
| --- | --- | --- | --- | --- |
| [`PavedRoads`](/keys/pavedroads/) | 15 | Paved roads | yes | yes |
| [`PavedRoadEnds`](/keys/pavedroadends/) | 4 | Ends of paved roads | no | yes |
| [`Medians`](/keys/medians/) | 14 | Strips in the middle of paved roads | yes | yes |
| [`MiscPaveTile`](/keys/miscpavetile/) | 14 | Damaged and patched pavement | yes | yes |
| [`DirtRoadCurve`](/keys/dirtroadcurve/) | 101 | Dirt roads, over several sets | no | yes |
| [`DirtRoadJunction`](/keys/dirtroadjunction/) | 11 | Junctions of dirt roads | no | yes |

### Slopes and cliffs

| Setting | Tiles | Contents | Normal maps | Random maps |
| --- | --- | --- | --- | --- |
| [`RampBase`](/keys/rampbase/) | 20 | Slopes of one cell | yes | yes |
| [`RampSmooth`](/keys/rampsmooth/) | 12 | Slopes that begin or end on level ground | yes | yes |
| [`MMRampBase`](/keys/mmrampbase/) | 2 | Marble madness version of `RampBase` | yes | no |
| [`SlopeSetPieces`](/keys/slopesetpieces/) | 10 | Slopes of several cells | yes | yes |
| [`SlopeSetPieces2`](/keys/slopesetpieces2/) | 10 | Marble madness version of `SlopeSetPieces` | yes | no |
| [`DestroyableCliffs`](/keys/destroyablecliffs/) | 2 | Cliffs that can collapse | yes | no |
| [`CliffSet`](/keys/cliffset/) | 40 | Cliffs | no | yes |
| [`CliffRamps`](/keys/clifframps/) | 20 | Slopes that are treated like cliffs | no | yes |
| [`CrystalCliff`](/keys/crystalcliff/) | 6 | Cliffs with crystals | yes | in temperate |
| [`WaterCliffs`](/keys/watercliffs/) | 28 | Cliffs at the water | no | yes |
| [`WaterCaves`](/keys/watercaves/) | 8 | Caves at the water | no | yes |

### Water and ice

| Setting | Tiles | Contents | Normal maps | Random maps |
| --- | --- | --- | --- | --- |
| [`WaterSet`](/keys/waterset/) | 14 | Water | yes | yes |
| [`ShorePieces`](/keys/shorepieces/) | 42 | Shores | yes | yes |
| [`WaterfallNorth`](/keys/waterfallnorth/) | 4 | Waterfalls to the north | yes | yes |
| [`WaterfallEast`](/keys/waterfalleast/) | 4 | Waterfalls to the east | yes | yes |
| [`WaterfallSouth`](/keys/waterfallsouth/) | 4 | Waterfalls to the south | yes | yes |
| [`WaterfallWest`](/keys/waterfallwest/) | 4 | Waterfalls to the west | yes | yes |
| [`Ice1Set`](/keys/ice1set/) | 64 | Ice | yes | in snow |
| [`Ice2Set`](/keys/ice2set/) | 64 | Ice, second version | yes | in snow |
| [`Ice3Set`](/keys/ice3set/) | 64 | Ice, third version | yes | in snow |
| [`IceShoreSet`](/keys/iceshoreset/) | 48 | Ground next to ice | no | in snow |

Ice only cracks, breaks and grows in a theater with [`IsIceGrowthEnabled=yes`](/keys/isicegrowthenabled/).

If a theater has no waterfalls and isn't used for random maps, set the four waterfalls to the same number as `WaterSet`.

### Tunnels

The four tiles are the entrances to the east, south, west and north, in this order. Their land type in the tile file has to be `Tunnel`, and the map needs the route of each tunnel in the section `[Tubes]`.

| Setting | Tiles | Contents | Normal maps | Random maps |
| --- | --- | --- | --- | --- |
| [`Tunnels`](/keys/tunnels/) | 4 | Entrances of road tunnels | yes | no |
| [`TrackTunnels`](/keys/tracktunnels/) | 4 | Entrances of railway tunnels | yes | no |
| [`DirtTunnels`](/keys/dirttunnels/) | 4 | Entrances of dirt road tunnels | yes | no |
| [`DirtTrackTunnels`](/keys/dirttracktunnels/) | 4 | Entrances of dirt railway tunnels | yes | no |

### Bridges

High bridges have one tile set for roads and one for railways. Each set has 16 tiles in the same order, and ten settings with the position of a tile in the set, counted from `1`:

```ini title="theater control file"
[General]
BridgeSet=              ; integer, tile set with the road bridges
TrainBridgeSet=         ; integer, tile set with the railway bridges

; integers, always set these numbers
BridgeTopLeft1=1        ; west end
BridgeTopLeft2=2        ; west end, second version
BridgeBottomRight1=3    ; east end
BridgeBottomRight2=3
BridgeTopRight1=4       ; north end
BridgeTopRight2=5       ; north end, second version
BridgeBottomLeft1=6     ; south end
BridgeBottomLeft2=6
BridgeMiddle1=7         ; middle, from west to east, 5 tiles
BridgeMiddle2=12        ; middle, from north to south, 5 tiles
```

Units only find their way across bridges with this order. Without the settings, bridges can't be damaged or repaired correctly.

The five tiles in the middle show the bridge undamaged, damaged at the first end, damaged at the second end, damaged at both ends, and collapsed.

Low bridges are overlays and don't use these settings.
