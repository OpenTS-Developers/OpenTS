---
title: Mission settings
summary: "How to set up a map file: its name and player, the houses with their money and allies, the size of the map, and the dropships that the player can fill."
category: maps-scenarios
keys:
  - ActsLike
  - Allies
  - AllowableUnitMaximums
  - AllowableUnits
  - AltHomeCell
  - Category
  - Color
  - Credits
  - Edge
  - Fill
  - HomeCell
  - LocalSize
  - Name
  - NewINIFormat
  - Player
  - PlayerControl
  - RequiredAddOn
  - SavourDelay
  - Size
  - SkipScore
  - SpeechSide
  - StartingDropships
  - TechLevel
  - Theater
  - Theme
related:
  - type: system
    id: campaign-progression
  - type: system
    id: trigger-springing
  - type: system
    id: countries
  - type: system
    id: ai-base-building
  - type: system
    id: lighting
  - type: system
    id: starting-forces
  - type: format
    id: scenario-objects
  - type: format
    id: scenario-terrain
---

A map file contains the terrain, the units and buildings on it, and the settings of a mission or multiplayer map. It is written like the other [INI files](/formats/ini-syntax/). The easiest way to make one is to use a map editor such as the [World-Altering Editor](https://github.com/CnCNet/WorldAlteringEditor), and all settings on this page can also be changed in a text editor.

This is a small mission, without its [terrain](/formats/scenario-terrain/):

```ini title="map file"
[Basic]
Name=First Contact
Player=GDI
NewINIFormat=4

[Houses]
0=GDI
1=Nod
2=Neutral
3=Special

[GDI]
PlayerControl=yes
TechLevel=3
Credits=50              ; 5000 credits

[Map]
Size=0,0,80,80
LocalSize=2,2,76,72
Theater=TEMPERATE

[Units]
0=GDI,MCV,256,80,80,64,Guard,None,0,-1,0,-1,1,1 ; X 80, Y 80 is the middle
```

A mission doesn't end by itself, even if all enemies are destroyed. It normally needs [triggers](/systems/trigger-springing/) for this, with the actions [Winner is...](/mapping/actions/taction-win/) and [Loser is...](/mapping/actions/taction-lose/). Use the house from `Player` for both. To start the mission from the menu, add a [campaign](/systems/campaign-progression/).

## Multiplayer maps

A map for skirmish and multiplayer doesn't need `Player`, `[Houses]` or sections for houses, because the players choose their countries before the match. Instead, it needs starting positions, which are the waypoints `0` to `7`:

```ini title="map file"
[Basic]
Name=Two Rivers
NewINIFormat=4

[Map]
Size=0,0,80,80
LocalSize=2,2,76,72
Theater=TEMPERATE

[Waypoints]
0=100060                ; first starting position, X 60, Y 100
1=60100                 ; second starting position, X 100, Y 60
```

The number of these waypoints is the number of players that the map is for. [Skirmish and multiplayer games](/systems/starting-forces/#multiplayer-maps) explains how to add the map to the list in the game. Units and buildings on the map can belong to `Neutral`, or to [whoever starts at a certain position](/formats/scenario-objects/#spawn-houses).

## Units and buildings

The units and buildings that are there from the start are in the sections `[Units]`, `[Infantry]`, `[Aircraft]` and `[Structures]`. Each one has [a line](/formats/scenario-objects/) with its owner, health, position and other fields. Units also have a [mission](/systems/target-selection/#starting-missions) there, such as `Guard` or `Hunt`.

To bring in units later, use a trigger with [reinforcements](/systems/ai-team-production/#reinforcements).

## Waypoints

Waypoints are numbered places on the map, which triggers and teams use. The section `[Waypoints]` contains their numbers and cells:

```ini title="map file"
[Waypoints]
98=80080                ; Y × 1000 + X, here X 80, Y 80
```

The numbers go from `0` to `32766`. See [Scenario waypoints](/formats/scenario-waypoints/) for the section's syntax. Some numbers have a fixed purpose:

| Waypoint | Purpose |
| --- | --- |
| `0` to `7` | Starting positions in skirmish and multiplayer |
| `98` | Where the view starts in a mission, unless you set another [`HomeCell`](/systems/mission-settings/#starting-view) |
| `99` | Where some aircraft unload their passengers if their TeamType has no `Waypoint` |

TeamTypes and most trigger actions use [letters](/formats/scenario-triggers/#waypoints) instead: `A` is `0`, `Z` is `25`, `AA` is `26`, `CU` is `98`, and `AVLG` is `32766`.

## Rules in maps

A map can also contain sections from `rules.ini`. They only change the rules on this map:

```ini title="map file"
[MMCH]                  ; Titan
Strength=600
```

In a mission, the game also reads a rules file with the name of the map, such as `mymap1.ini` for `MYMAP1.MAP`. It is read after the houses, units and buildings of the map, so don't use it for settings of houses, such as `Credits`.

## Basic settings

These settings are for the map as a whole:

```ini title="map file"
[Basic]
NewINIFormat=0          ; integer, always set it to 4
Name=<none>             ; string, up to 43 characters
Player=                 ; country of the player, set it in every mission
RequiredAddOn=0         ; integer, 0 or 1, set 1 in Firestorm missions
SpeechSide=             ; side with the EVA voice, default is the side of Player
Theme=                  ; ThemeType, the first music track
```

Leave `Player`, `RequiredAddOn` and `SpeechSide` out of maps for skirmish and multiplayer.

The side of the `Player` determines the artwork of the sidebar. With `SpeechSide`, the EVA of another side can speak in the mission.

[Movies, briefings and the next mission](/systems/campaign-progression/) are also set in `[Basic]`.

### Starting view

A mission starts with the view on a [waypoint](/systems/mission-settings/#waypoints):

```ini title="map file"
[Basic]
HomeCell=98             ; integer, 0 to 32766, waypoint
AltHomeCell=98          ; integer, 0 to 32766, if global variable 0 is set
```

`AltHomeCell` is for a mission that can begin at another place, depending on what the player did before. The global variable has to be set before the mission begins, normally by a trigger in the previous mission with the action [Global Set](/mapping/actions/taction-set-global/).

If the selected waypoint isn't placed on the map, the view starts in the middle of the map.

In skirmish and multiplayer, the view starts at the player's units instead.

### Mission end

When a trigger has decided that the player wins or loses, the game normally goes on for a moment. After a win, the score screen follows:

```ini title="map file"
[Basic]
SkipScore=no            ; boolean, yes: no score screen
```

```ini title="rules.ini"
[AudioVisual]
SavourDelay=.03         ; float, minutes at 15 fps, time until the game ends
```

`SavourDelay` also applies to skirmish and multiplayer.

## Mission houses

Each country in a mission is a house with its own money, units and buildings. Its settings are in a section with the name of the country:

```ini title="map file"
[Houses]
0=GDI                   ; a country with a house in this mission
1=Nod

[SOMEHOUSE]             ; house, such as GDI
PlayerControl=no        ; boolean, yes: the player commands it
TechLevel=              ; integer, default is the number of the mission
Credits=0               ; integer, in hundreds: 50 is 5000 credits
Allies=                 ; list of countries, no spaces after the commas
Color=                  ; ColorScheme, default is the color of the country
Edge=North              ; North, East, South or West, for reinforcements
```

Only list the countries that the mission needs. Their order doesn't matter. `Neutral`, `Special` and the country from `Player` always get a house, even if they aren't in the list. Without a `[Houses]` list, every country of the rules gets one. Units, buildings and triggers of a country without a house are left out.

Set `PlayerControl=yes` for the house from `Player` too, or it has the [difficulty level](/systems/difficulty/) of the AI.

`Allies` only works in one direction: with `Allies=Nod` in `[GDI]`, GDI doesn't attack Nod, but Nod still attacks GDI. For an alliance, enter each house in the list of the other.

A team with a `Waypoint` enters the map at the edge that is nearest to it. `Edge` is mainly for teams without one.

The AI only builds in a mission if its house has a [base plan](/systems/ai-base-building/#base-plans-in-maps) and [is allowed to](/systems/ai-base-building/#ai-in-missions). In skirmish and multiplayer, these house settings are ignored, except for [those for starting positions](/formats/scenario-objects/#spawn-houses).

### Additional houses

A mission can have more houses than the rules have countries, such as a second Nod base with its own money and allies. Add a new country to the list:

```ini title="map file"
[Houses]
0=GDI
1=Nod
2=NOD2                  ; new house

[NOD2]
Side=Nod
ActsLike=Nod            ; country, normally the house itself by default
Color=DarkRed
Allies=Nod              ; also enter NOD2 in the list of [Nod]
```

With `ActsLike`, the house's Construction Yards can build the same as the other country's. Without it, a new house normally can't build any buildings, because it isn't in their [`Owner`](/keys/owner/).

## Map area

The size of the map and the part of it that players can use are two settings:

```ini title="map file"
[Map]
Size=1,1,50,50          ; X,Y,width,height, cells, X and Y are ignored
LocalSize=              ; X,Y,width,height, cells, default is the largest
Theater=                ; theater, default is the first in [Theaters]
Fill=Clear              ; Clear or Water, cells without terrain data
```

`LocalSize` is the playable area. Players can't scroll out of it, and the radar map only shows this part. Its X and Y are the horizontal and vertical distances from the upper left corner of the map, each at least 2 cells. It also has to end at least 2 cells before the right edge and 6 before the bottom. On a map of 80 × 80 cells, the largest one is `2,2,76,72`.

The width and height of the map can add up to at most 512.

Cells are counted in different directions than the width and height: X goes to the lower right on the screen, and Y to the lower left. So the X and Y of a cell can be higher than the width and height of the map: the cell in the middle of a map of 80 × 80 cells is X `80`, Y `80`.

A map can't change its size during a mission, but the trigger action [Resize Player View...](/mapping/actions/taction-resize-player-view/) changes the playable area.

## Dropship loadout

Before a mission, the player can fill up to three dropships with units:

```ini title="map file"
[Basic]
StartingDropships=0     ; integer, 0 to 3, number of dropships
AllowableUnits=         ; list of infantry and land vehicles, no spaces
AllowableUnitMaximums=  ; list of integers, -1: offered, 0: not offered
```

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Category=               ; CategoryType, Civilian: not offered by default
```

The screen appears after the briefing, and again when the mission is restarted. It shows the cameo and `Name` of each unit, and the `Name` of its primary weapon. Keep these names below 30 characters, or the game can crash. Each dropship has room for five units. A click on a picture adds the unit, a click on a loaded unit removes it, and the space bar starts the mission.

The units together can't cost more than the player's house has at the start, so set its [`Credits`](/keys/credits/) high enough. Money from the previous mission isn't included. The player doesn't pay for the units, so the house still has all its credits when the mission starts.

Without `AllowableUnits`, the player can choose from all infantry and vehicles with:

- the player's country in their [`Owner`](/keys/owner/)
- a [`TechLevel`](/keys/techlevel/#scope-aircrafttype) that isn't `-1` and isn't above the house's tech level
- a [`Cost`](/keys/cost/#scope-aircrafttype) of more than 10
- a `Category` other than `Civilian`, if they are infantry

With `AllowableUnits`, the player can choose from this list instead, as long as the player's country is in the `Owner` of the unit. Enter one number in `AllowableUnitMaximums` for each unit.

### Dropship delivery

The dropships don't arrive by themselves. For each one, a trigger has to bring a team with the action [Reinforcement (team)...](/mapping/actions/taction-reinforcements/) or [Reinforcement (team) [at waypoint]...](/mapping/actions/taction-reinforcements-special/). All of them can use the same TeamType:

```ini title="map file"
[TeamTypes]
0=DROPTEAM

[DROPTEAM]
House=GDI               ; the house from Player
Waypoint=W              ; waypoint 22
TaskForce=DROPFORCE
Script=DROPSCRIPT

[TaskForces]
0=DROPFORCE

[DROPFORCE]
0=1,DSHP                ; the only line

[ScriptTypes]
0=DROPSCRIPT

[DROPSCRIPT]
0=3,22                  ; move to waypoint 22
1=8,1                   ; unload, only the dropship remains in the team
2=3,13                  ; move to waypoint 13, outside the playable area
```

The first of these teams brings the first dropship with its units, and the next one brings the second. The TaskForce must only have this one line, and the aircraft has to be `DSHP`, with a [`Passengers`](/keys/passengers/) of at least `1`.

If the player doesn't put any units into a dropship, neither this dropship nor the ones after it arrive. After three filled dropships, further teams bring empty ones.

:::caution
A TaskForce with only `DSHP` never arrives for any other house, in skirmish and multiplayer, or in a mission without `StartingDropships`. To bring a normal dropship there, add its passengers to the TaskForce.
:::
