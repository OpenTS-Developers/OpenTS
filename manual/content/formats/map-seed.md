---
format_id: map-seed
title: Map seed files
summary: "A map seed file contains the settings of a random map, which the game builds when a match starts."
kind: file
filenames:
  - "*.SED"
key_scopes:
  - file: map seed file
    section:
      kind: literal
      name: RandomMap
source_files:
  - code/mapgen.cpp
  - code/scenario.cpp
---

A map seed file contains the settings of a [random map](/systems/map-generation/), but no terrain. The game builds the map from it each time a match starts:

```ini title="MyMap.SED"
[RandomMap]
Description=Large lakes for four
Seed=12345
NumPlayers=4
Width=2
Height=2
Biome=2                 ; temperate
Time=1                  ; afternoon
RegionSize=40
Accessibility=50
Ruggedness=20
WaterAmount=60
Vegetation=50
UrbanPresence=2
Tiberium=50
TiberiumLayout=50
```

The same file always gives the same map, unless the rules or the theater change. For a new map in every match, use a map file with [`RandomMap=yes`](/keys/randommap/) instead. The settings in its `[RandomMap]` section are the same, but `Seed` has no effect there.

## Files

| File | Place | Use |
| --- | --- | --- |
| Any other name with the extension `.SED`, up to 31 characters | [`Saved Games`](/formats/save-games/) folder | **Save Map** in the dialog creates it. **Load Map** shows all of them, with their `Description` |
| `RandMap.Sed` | With the other files of the game | The map of the current match. The game overwrites it each time a player accepts a random map in the dialog |

To share a random map, send the `.SED` file to the other player, who copies it into the `Saved Games` folder.

A client can also start a match with a `.SED` file as the map. The game only looks for it in the `Saved Games` folder, unless its name is `RandMap.Sed`. Upper and lower case don't matter in the file names.

## Settings

All settings are in `[RandomMap]`:

| Setting | Values | If it is missing | Contents |
| --- | --- | --- | --- |
| [`Description`](/keys/description/#scope-random-map-generation) | Text, up to 127 characters, or 43 in the lobby | No name in the lists | Name of the map |
| [`Seed`](/keys/seed/) | 0 to 65535 | `0` | Another number gives another map |
| [`NumPlayers`](/keys/numplayers/) | 2 to 8 | `2`. Always set it in a map file with `RandomMap=yes` | Number of start positions |
| [`Width`](/keys/width/#scope-random-map-generation) | 0 to 3 | `0` | One of [four sizes](/systems/map-generation/#map-size), not a number of cells |
| [`Height`](/keys/height/#scope-random-map-generation) | 0 to 3 | `0` | One of [four sizes](/systems/map-generation/#map-size), not a number of cells |
| [`Biome`](/keys/biome/) | 0 to 4, or 0 to 3 without Firestorm | `0` | Tundra, taiga, temperate, desert or mutated |
| [`Time`](/keys/time/) | 0 to 3 | `1` | Morning, afternoon, dusk or night |
| [`RegionSize`](/keys/regionsize/) | 0 to 100 | `0` | Size of areas without cliffs |
| [`Accessibility`](/keys/accessibility/) | 0 to 100 | `0` | Chance for more slopes at cliffs |
| [`Ruggedness`](/keys/ruggedness/) | 0 to 100 | `0` | Hills |
| [`WaterAmount`](/keys/wateramount/) | 0 to 100 | `0` | Lakes and rivers |
| [`Vegetation`](/keys/vegetation/) | 0 to 100 | `0` | Woods and grass |
| [`UrbanPresence`](/keys/urbanpresence/) | 0 to 100, the same from 5 up | `0` | Towns and villages |
| [`Tiberium`](/keys/tiberium/#scope-random-map-generation) | 1 to 100 | `1` | Amount of Tiberium |
| [`TiberiumLayout`](/keys/tiberiumlayout/) | 0 to 100 | `0` | Number of Tiberium fields |
| [`TiberiumWildlife`](/keys/tiberiumwildlife/) | 0 to 100, but use 50 at most, only with Firestorm | `0` | Creatures in the Tiberium |
| [`VeinholeMonsters`](/keys/veinholemonsters/) | 0 to 5, only with Firestorm | `0` | Number of veinhole monsters |
| [`UseIonStorms`](/keys/useionstorms/) | `yes` or `no`, only with Firestorm | `no` | Ion storms |
| [`UseTransitions`](/keys/usetransitions/) | `yes` or `no`, only with Firestorm | `no` | Changes of the light during the match |
| [`UseBlueTiberium`](/keys/usebluetiberium/) | `yes` or `no` | Has no effect | Does nothing, but the dialog writes it |

All numbers are whole numbers. If a number is too low or too high, the game normally uses the nearest value that is allowed. `NumPlayers=9`, for example, makes a map for eight players.

Without Firestorm, `Biome=4` is the same as `2`, and the settings marked "only with Firestorm" are off.
