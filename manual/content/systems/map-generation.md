---
title: Random maps
summary: "How to make random maps in the game or with a file, what each setting changes, and what a mod has to keep for the map generator."
category: maps-scenarios
keys:
  - Accessibility
  - Biome
  - Description
  - Height
  - IonAmbient
  - IonBlue
  - IonGreen
  - IonGround
  - IonLevel
  - IonRed
  - NumPlayers
  - RandomMap
  - RegionSize
  - Ruggedness
  - Seed
  - Tiberium
  - TiberiumLayout
  - TiberiumWildlife
  - Time
  - UrbanPresence
  - UseIonStorms
  - UseTransitions
  - Vegetation
  - VeinholeMonsters
  - WaterAmount
  - Width
related:
  - type: format
    id: map-seed
  - type: format
    id: theater-control
  - type: system
    id: ion-storms
  - type: system
    id: tiberium
  - type: system
    id: veins
  - type: system
    id: crates
---

The game can build maps for skirmish and multiplayer from a few settings, such as the size of the map and the amount of water. There are three ways to get a random map:

| Way | What it is good for |
| --- | --- |
| [Dialog](/systems/map-generation/#dialog) in the game | Players can make a map without any files |
| [Map seed file](/systems/map-generation/#seed-files) | The same map in every match, to share it or to set exact values |
| [Map file](/systems/map-generation/#map-files) with `RandomMap=yes` | A new map in every match, with your own rules and triggers |

## Dialog

Players open the dialog with **Create Random Map** in the map list of a skirmish or multiplayer game. Some controls don't have the same name as the setting in the files:

| Control | Setting | Values in the dialog |
| --- | --- | --- |
| Environment | [`Biome`](/keys/biome/) | Tundra, taiga, temperate, desert, and mutated with Firestorm |
| Time of Day | [`Time`](/keys/time/) | Morning, afternoon, dusk, night |
| Map Width, Map Height | [`Width`](/keys/width/#scope-random-map-generation), [`Height`](/keys/height/#scope-random-map-generation) | Four sizes, depending on the number of players |
| Players | [`NumPlayers`](/keys/numplayers/) | 2 to 8 |
| Cliffs | [`RegionSize`](/keys/regionsize/) | 0 to 100, a higher value makes **fewer** cliffs |
| Accessability | [`Accessibility`](/keys/accessibility/) | 0 to 100 |
| Hills | [`Ruggedness`](/keys/ruggedness/) | 0 to 100 |
| Tiberium Amount | [`Tiberium`](/keys/tiberium/#scope-random-map-generation) | 1 to 100 |
| Tiberium Fields | [`TiberiumLayout`](/keys/tiberiumlayout/) | 0 to 100 |
| Water | [`WaterAmount`](/keys/wateramount/) | 0 to 100 |
| Vegetation | [`Vegetation`](/keys/vegetation/) | 0 to 100 |
| Cities | [`UrbanPresence`](/keys/urbanpresence/) | 0 to 100, but everything above 5 is the same as 5 |
| Veinholes | [`VeinholeMonsters`](/keys/veinholemonsters/) | 0 to 5, only with Firestorm |
| Ion Storms | [`UseIonStorms`](/keys/useionstorms/) | On or off, only with Firestorm |
| Transitions | [`UseTransitions`](/keys/usetransitions/) | On or off, only with Firestorm |
| Lifeforms | [`TiberiumWildlife`](/keys/tiberiumwildlife/) | On or off, only with Firestorm |

**Surprise Me** picks random values for everything except the number of players.

After changing a setting, press **Preview Map** again before you accept the map. Otherwise the lobby can show the picture of the previous map, while the match uses the new settings.

## Seed files

A map seed file contains the settings of a random map, but no terrain. **Save Map** in the dialog creates one, and you can also write it yourself:

```ini title="map seed file"
[RandomMap]
Description=            ; string, name of the map in the dialog
Seed=0                  ; integer, 0 to 65535, another number: another map
; the settings from the sections below
```

The game builds the map again each time a match starts. The same settings with the same `Seed` always give the same map, unless the rules or the theater change.

Players open the file with **Load Map** in the dialog. [Map seed files](/formats/map-seed/) has a complete example and says where to put them.

## Map files

A normal map file can have random terrain too. You can add your own rules and triggers to it, and players choose it in the map list like any other map:

```ini title="map file"
[Basic]
RandomMap=no            ; boolean, yes: builds the map from [RandomMap]

[RandomMap]
NumPlayers=2            ; integer, 2 to 8, don't leave it out
; other settings as in a map seed file, except Seed
```

The map is normally different in each match, but the same for all players of a match. A client can start a match with a fixed seed to get the same map again.

Don't add terrain, units, buildings or start positions to the file. The generator makes its own, and you can't know what the terrain will look like.

## Map size

The number of players determines how large a random map can be. `Width` and `Height` choose one of four sizes for this number:

```ini title="map seed file"
[RandomMap]
NumPlayers=2            ; integer, 2 to 8
Width=0                 ; integer, 0 to 3
Height=0                ; integer, 0 to 3
```

| Players | Cells with `0` | Cells with `1` | Cells with `2` | Cells with `3` |
| --- | --- | --- | --- | --- |
| 2 | 50 | 66 | 83 | 100 |
| 3 | 65 | 81 | 98 | 115 |
| 4 | 75 | 92 | 110 | 128 |
| 5 | 85 | 103 | 121 | 140 |
| 6 | 100 | 120 | 140 | 160 |
| 7 | 120 | 136 | 153 | 170 |
| 8 | 135 | 148 | 161 | 175 |

The table applies to both width and height. You can't set other sizes.

## Biomes

The biome determines the theater and what the terrain looks like:

```ini title="map seed file"
[RandomMap]
Biome=0                 ; integer, 0 to 4
```

| Biome | Theater | Terrain |
| --- | --- | --- |
| `0`, tundra | `SNOW` | [Ice](/systems/terrain/#ice) instead of water, no cliffs, few trees, villages |
| `1`, taiga | `SNOW` | Water, cliffs, villages |
| `2`, temperate | `TEMPERATE` | Water, cliffs, grass, towns with paved roads |
| `3`, desert | `TEMPERATE` | Sand, cliffs, little water and no rivers, few trees, towns with paved roads |
| `4`, mutated | `TEMPERATE` | As temperate, but also with blue mold, crystals and swamps. Only with Firestorm |

You can't add biomes or choose other theaters for them. If you change the tile sets of `SNOW` or `TEMPERATE`, keep the [tile sets that random maps need](/systems/theaters/#special-tile-sets).

## Time of day

The time of day determines how bright the map is, and whether there are floodlights around the start positions. With Firestorm, the light can also change during the match:

```ini title="map seed file"
[RandomMap]
Time=1                  ; integer, 0 to 3
UseTransitions=no       ; boolean, yes: light changes, needs Firestorm
```

| Time | Brightness | Floodlights for each player | File for `UseTransitions=yes` |
| --- | --- | --- | --- |
| `0`, morning | .75 | None | `morning.ini` |
| `1`, afternoon | 1 | None | `day.ini` |
| `2`, dusk | .75 | 2 | `dusk.ini` |
| `3`, night | .5 | 4 | `night.ini` |

The brightness is the same as [`Ambient`](/keys/ambient/) on other maps. In theaters with [`IsArctic=yes`](/keys/isarctic/), these brightness values are multiplied by .75. This normally applies to tundra and taiga maps.

With `UseTransitions=yes`, the triggers in the file change the light and switch the floodlights on and off. Each player then has four floodlights at any time of day.

A start position has no floodlights if there isn't enough room for them.

## Cliffs and hills

Cliffs separate areas of high and low ground, and slopes connect them. Hills are gentler: units can drive over them.

```ini title="map seed file"
[RandomMap]
RegionSize=0            ; integer, 0 to 100, higher: fewer cliffs
Accessibility=0         ; integer, 0 to 100, higher: more slopes at cliffs
Ruggedness=0            ; integer, 0 to 100, higher: steeper hills, 0 is off
```

Cliffs and hills don't depend on each other. For a map that is mostly flat, use a high `RegionSize` and `Ruggedness=0`.

Tundra has no cliffs, so only `Ruggedness` has an effect there.

## Water, trees and towns

These settings add lakes and rivers, woods, and civilian towns to the map:

```ini title="map seed file"
[RandomMap]
WaterAmount=0           ; integer, 0 to 100, 0: no water
Vegetation=0            ; integer, 0 to 100, 0: no woods and no grass
UrbanPresence=0         ; integer, 0 to 100, same from 5 up, 0: no towns
```

How much a value gives also depends on the [biome](/systems/map-generation/#biomes). A desert has much less water and fewer trees than a temperate map with the same settings.

Water can have low bridges with [repair huts](/systems/terrain/#bridge-repair).

There are towns on temperate, desert and mutated maps, and villages on tundra and taiga. Both have civilians, cars and buildings that belong to `Neutral`. Some buildings in towns are already damaged when the match starts.

If the generator doesn't find enough room for something, the map gets less of it.

## Start positions

The start positions are as far apart as the terrain allows. If possible, ground units can drive from each of them to all others.

Around each start position, about 400 cells are normally free of Tiberium, woods, veinholes, hills and towns, so there is room for a base. The size of this area can't be changed. If the terrain doesn't have enough room for all start positions, the generator can hang, so use another seed or a larger map.

Players get their start positions as on [any other map](/systems/starting-forces/#starting-positions). In a LAN game, everyone downloads the map from the host.

## Tiberium and veinholes

Each player has a Tiberium field near the start position. The other fields are spread across the map:

```ini title="map seed file"
[RandomMap]
Tiberium=1              ; integer, 1 to 100, amount in the other fields
TiberiumLayout=0        ; integer, 0 to 100, higher: more other fields
TiberiumWildlife=0      ; integer, creatures, use 1 to 50, needs Firestorm
VeinholeMonsters=0      ; integer, 0 to 5, needs Firestorm
```

The other fields share the amount from `Tiberium`, so the more fields there are, the smaller each one is. They hardly affect the fields of the players. A player who starts further away from the other fields, on average, normally gets a larger one.

Fields can have two types of Tiberium: the one with [`Image=1`](/keys/image/#scope-tiberium) and, with Firestorm, the one with `Image=3`. The fields of all players have the same type. If it is the one with `Image=1`, they normally also have a [Tiberium tree](/systems/tiberium/#tiberium-trees). Some of the other fields have one too.

## Ion storms

With Firestorm, random maps can have [ion storms](/systems/ion-storms/):

```ini title="map seed file"
[RandomMap]
UseIonStorms=no         ; boolean, yes: loads ion.ini
```

`ion.ini` contains the triggers that start the storms, and the lighting during a storm:

```ini title="ion.ini"
[Lighting]
IonAmbient=             ; float, brightness, default depends on Time
IonRed=1                ; float, 0 to 2
IonGreen=1              ; float, 0 to 2
IonBlue=1               ; float, 0 to 2
IonGround=0             ; float, darkens everything
IonLevel=0              ; float, brighter by this per height level
```

These settings work as on [other maps](/systems/ion-storms/#lighting). The file is the same for all random maps, so choose values that fit every biome and time of day.

To change when the storms come and how long they last, change the triggers with the action [Ion Storm start...](/mapping/actions/taction-ion-storm-start/) in this file. Without them, there are normally no storms. You can also add settings from `[General]` of `rules.ini`, such as [`IonStormWarning`](/keys/ionstormwarning/). They only apply to random maps with `UseIonStorms=yes`.

If only one map should have different storms, make a [map file](/systems/map-generation/#map-files) with its own triggers and leave `UseIonStorms` off. The lighting then comes from `[Lighting]` in the map file.

After a storm, tundra and taiga maps are normally brighter than before.

## Required types

The map generator uses these types by their ID. Don't remove them from the rules, or the game can crash or hang when it builds a map. You can change their settings and artwork.

| Used for | Type | IDs |
| --- | --- | --- |
| Tiberium trees | TerrainType | `TIBTRE01` to `TIBTRE03` |
| Trees | TerrainType | `TREE01` to `TREE25` |
| Plants on mutated maps | TerrainType | `FONA01` to `FONA15` |
| Creatures | Vehicle | `JFISH`, `VISC_SML`, `VISC_LRG` |
| Creatures | Infantry | `DOGGIE` |
| Civilians | Infantry | `CIV1` to `CIV3` |
| Cars | Vehicle | `PICK`, `WINI`, `CAR`, `BUS` |
| Towns | BuildingType | `CITY01` to `CITY18`, `CAHOSP` |
| Villages | BuildingType | `ABAN01` to `ABAN15`, `CA0001` to `CA0021` |
| Bridge repair huts | BuildingType | `CABHUT` |
| Floodlights | BuildingType | `GALITE` |

For villages, any twelve of these buildings are enough.

The generator can't place new trees or buildings of your mod. To see them on random maps, replace the artwork of the ones in the table.

It uses Tiberium, bridges, rocks and veinholes by their position in `[OverlayTypes]`. Add new overlays [at the end of the list](/formats/rules-registries/#new-types), or random maps get the wrong ones.

Random maps also need the [countries](/systems/countries/#neutral-countries) `Neutral` and `Special`, which owns the floodlights.
