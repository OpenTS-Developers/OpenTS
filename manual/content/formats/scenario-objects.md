---
format_id: scenario-objects
title: Units and buildings in maps
summary: How a map file lists the vehicles, infantry, aircraft and buildings that are there from the start.
kind: file
source_files:
- code/unit.cpp
- code/infantry.cpp
- code/aircraft.cpp
- code/building.cpp
- code/trigtype.cpp
- code/tagtype.cpp
- code/house.cpp
- code/scenario.cpp
filenames:
- "<scenario>.INI"
- "*.MAP"
- "*.MPR"
related:
- type: format
  id: ini-syntax
- type: system
  id: mission-settings
- type: system
  id: starting-forces
- type: key
  id: House
- type: key
  id: Allies
- type: key
  id: NodeCount
- type: key
  id: UseMPAIBaseNodes
---

The units and buildings on a map are in the sections `[Units]` for vehicles, `[Infantry]`, `[Aircraft]` and `[Structures]`. Each has its own line. A map editor such as the [World-Altering Editor](https://github.com/CnCNet/WorldAlteringEditor) writes these lines, but you can also change them in a text editor:

```ini title="map file"
[Units]
2=Nod,TTNK,256,104,83,192,Area Guard,08308510,0,-1,0,-1,0,0

[Infantry]
0=Nod,E1,256,67,103,4,Area Guard,0,None,0,-1,0,0,1

[Structures]
1023493=NOD2,CA0001,256,78,77,0,None,0,0,1,0,0,None,None,None,0,1
```

:::danger
Don't leave a field empty, and don't leave one out in the middle. Otherwise the fields after it get the wrong values, or the game crashes. For no tag and no upgrade, write `None`.
:::

- The number in front of the `=` can be any number, but it has to be different for each line in the section.
- The part after the `=` can have up to 127 characters.
- A line is skipped if the type doesn't exist or the [owner](/formats/scenario-objects/#owners) isn't in the game.

These fields mean the same in all four sections:

| Field | Example | What to enter |
| --- | --- | --- |
| Owner | `Nod` | A country, or a [starting position](/formats/scenario-objects/#spawn-houses) such as `Spawn1` |
| Type | `TTNK` | ID of the vehicle, infantry, aircraft or building |
| Health | `256` | `1` to `256`, where `256` is full health |
| X, Y | `104,83` | The [cell](/systems/mission-settings/#map-area). For a building, the top corner of its foundation |
| Direction | `192` | `0` to `255`, clockwise: `0` north, `64` east, `128` south, `192` west. North is the upper right on the screen |
| Tag | `08308510` | ID of a [tag](/formats/scenario-triggers/#tags), or `None` |

These are only for units:

| Field | Example | What to enter |
| --- | --- | --- |
| Mission | `Area Guard` | What the unit does at first, from the [list of missions](/reference/enums/mission/). Normally `Guard`, `Area Guard` or `Hunt` |
| Veterancy | `0` | `0` for a rookie, `100` for a veteran, `200` for elite. The limit is 100 × [`VeteranCap`](/keys/veterancap/) |
| Group | `-1` | Number of a [group](/systems/ai-team-production/#groups), or `-1` for none |
| On bridge | `0` | `1` if the unit stands on a bridge, `0` if it stands on the ground or under the bridge |
| Recruitable | `0` | `1` if teams with `Autocreate=no` can [recruit](/systems/ai-team-production/#recruiting) the unit, `0` if not |
| Autocreate recruitable | `0` | The same for teams with `Autocreate=yes` |

In skirmish and multiplayer, units of the AI ignore this mission. Most of them just stand there at first.

## Vehicles

```ini title="map file"
[Units]
2=Nod,TTNK,256,104,83,192,Area Guard,08308510,0,-1,0,-1,0,0
```

| Field | In the example |
| --- | --- |
| Owner | `Nod` |
| Type | `TTNK` |
| Health | `256` |
| X, Y | `104,83` |
| Direction | `192` |
| Mission | `Area Guard` |
| Tag | `08308510` |
| Veterancy | `0` |
| Group | `-1` |
| On bridge | `0` |
| Follower | `-1` |
| Recruitable | `0` |
| Autocreate recruitable | `0` |

### Followers

The field "Follower" connects the vehicles of a [train](/systems/movement-and-terrain/#trains). Enter the position of the line of the next vehicle in `[Units]`, counted from `0`, or `-1` for none. The numbers in front of the `=` don't matter for this. Lines that the game skips, such as those with an unknown type, count too. The next vehicle can be anywhere in the list.

## Infantry

```ini title="map file"
[Infantry]
0=Nod,E1,256,67,103,4,Area Guard,0,None,0,-1,0,0,1
```

The mission is in front of the direction here, unlike in `[Units]`:

| Field | In the example |
| --- | --- |
| Owner | `Nod` |
| Type | `E1` |
| Health | `256` |
| X, Y | `67,103` |
| Spot | `4` |
| Mission | `Area Guard` |
| Direction | `0` |
| Tag | `None` |
| Veterancy | `0` |
| Group | `-1` |
| On bridge | `0` |
| Recruitable | `0` |
| Autocreate recruitable | `1` |

The spot is the place inside the cell: `0` in the center, `1` at the top, `2` right, `3` left and `4` at the bottom. Use a different spot for each infantry unit in the same cell, because the game doesn't move them apart. Other numbers can crash the game.

## Aircraft

```ini title="map file"
[Aircraft]
0=GDI,ORCA,256,60,70,64,Guard,None,0,-1,1,1
```

| Field | In the example |
| --- | --- |
| Owner | `GDI` |
| Type | `ORCA` |
| Health | `256` |
| X, Y | `60,70` |
| Direction | `64` |
| Mission | `Guard` |
| Tag | `None` |
| Veterancy | `0` |
| Group | `-1` |
| Recruitable | `1` |
| Autocreate recruitable | `1` |

## Buildings

```ini title="map file"
[Structures]
1023493=NOD2,CA0001,256,78,77,0,None,0,0,1,0,0,None,None,None,0,1
```

| Field | In the example | What to enter |
| --- | --- | --- |
| Owner | `NOD2` | |
| Type | `CA0001` | |
| Health | `256` | |
| X, Y | `78,77` | |
| Direction | `0` | |
| Tag | `None` | |
| AI may sell | `0` | `1` if the AI can [sell the building](/systems/ai-base-building/#selling-and-rebuilding) in a mission |
| Rebuild | `0` | Has no effect. Write `0` |
| Powered | `1` | `1` if the building is on, `0` if it is turned off. Only for buildings that use power or have [`Powered=yes`](/keys/powered/) |
| Number of upgrades | `0` | `0` to `3` |
| Spotlight | `0` | [Movement of the spotlight](/reference/enums/spotlight-behavior/), only for buildings with [`HasSpotlight=yes`](/keys/hasspotlight/) |
| Upgrade 1, 2, 3 | `None,None,None` | IDs of the upgrades, or `None` |
| AI repairs | `0` | `1` if the AI can [repair the building](/systems/ai-base-building/#ai-building-repair) in a mission |
| Show real name | `1` | `1` if players see the name of an enemy building, `0` for a general name. With [`Nominal=yes`](/keys/nominal/), players always see the building's real name |

:::danger
Don't set the number of upgrades above `3`, or the game can crash.
:::

## Owners

The owner is a country, by its ID or its [`Name`](/keys/name/). In a mission, it has to be one of the [houses](/systems/mission-settings/#mission-houses) of the map.

In skirmish and multiplayer, a country means the first player with this country. If nobody plays it, or only an observer has chosen it, its units and buildings are missing. To give something to a certain player, use a starting position instead.

Use `Neutral` for civilians and other things that don't belong to a player. In skirmish and multiplayer, it is always there.

The owners of [triggers](/formats/scenario-triggers/) and [TeamTypes](/keys/house/) can be written in the same way. A trigger is removed if its owner isn't in the game.

## Spawn houses

In skirmish and multiplayer, `Spawn1` to `Spawn8` mean whoever starts at a certain position, no matter which country they have chosen:

```ini title="map file"
[Units]
0=Spawn1,HARV,256,60,98,64,Harvest,None,0,-1,0,-1,1,1

[Structures]
0=Spawn2,GACTWR,256,98,60,0,None,0,0,1,0,0,None,None,None,1,0
```

`Spawn1` starts at [waypoint](/systems/mission-settings/#waypoints) `0`, `Spawn2` at waypoint `1`, and so on. You can also write `<Player @ A>` to `<Player @ H>`. Upper and lower case don't matter, but there is no space in `Spawn1`. Don't use these names for countries.

If nobody starts at the position, its units, buildings and triggers are missing. In that case, triggers can't bring in teams with this [`House`](/keys/house/). In missions, these names don't work.

Players at a position can also have settings in a section such as `[Spawn1]`:

- [`Allies`](/keys/allies/#skirmish-and-multiplayer)
- a base plan for the AI with [`NodeCount`](/keys/nodecount/), if the map has [`UseMPAIBaseNodes=yes`](/keys/usempaibasenodes/)

### Numbers in triggers

In trigger events, trigger actions and scripts that take the number of a house, the starting positions have these numbers:

| Owner | Number | Other number with the same effect |
| --- | --- | --- |
| `Spawn1` | `50` | `4475` |
| `Spawn2` | `51` | `4476` |
| `Spawn3` | `52` | `4477` |
| `Spawn4` | `53` | `4478` |
| `Spawn5` | `54` | `4479` |
| `Spawn6` | `55` | `4480` |
| `Spawn7` | `56` | `4481` |
| `Spawn8` | `57` | `4482` |

All other numbers are positions in the list of countries, counted from `0`. If nobody plays the country or starts at the position, most events and actions do nothing. The page of each [event](/mapping/events/) and [action](/mapping/actions/) says what happens.

## Old maps

In maps with a [`NewINIFormat`](/keys/newiniformat/) below `4`, X and Y are a single number, Y × 128 + X. The other fields are the same:

```ini title="map file"
[Units]
0=GDI,MCV,256,5180,64,Guard,None,0,-1,0,-1,1,1 ; X 60, Y 40
```

Some maps also leave out fields at the end of a line. For vehicles and aircraft, you can omit the Veterancy field and all fields after it. For infantry, you can omit the Direction field and all fields after it. For buildings, you can omit all fields after the Tag field. The game then uses these values:

| Field | Without it |
| --- | --- |
| Direction of infantry | `0` |
| Tag of infantry | `None` |
| Veterancy, On bridge | `0` |
| Group, Follower | `-1` |
| Recruitable, Autocreate recruitable | `1` |
| AI may sell, Rebuild, AI repairs, Show real name | `0` |
| Powered, Spotlight | `1` |
| Number of upgrades | `0` |

If the number of upgrades is higher than the number of IDs, the building can get upgrades of an earlier building in the list.
