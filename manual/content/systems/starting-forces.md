---
title: Skirmish and multiplayer games
summary: "How to make a map for skirmish and multiplayer, what the game options do, and which units everyone starts with."
category: maps-scenarios
keys:
  - AllowedToStartInMultiplayer
  - BaseUnit
  - Bases
  - BridgeDestruction
  - Cost
  - Crates
  - Description
  - InitialVeteran
  - MaxMoney
  - Money
  - Name
  - Official
  - Owner
  - TechLevel
  - UnitCount
related:
  - type: system
    id: mission-settings
  - type: system
    id: map-generation
  - type: system
    id: countries
  - type: system
    id: difficulty
  - type: system
    id: crates
  - type: system
    id: observers
  - type: format
    id: multiplayer-rules
  - type: format
    id: spawn-ini
---

In a skirmish or multiplayer match, everyone starts at a different place on the map, normally with credits, an MCV and some random units. The [game options](/systems/starting-forces/#game-options) determine how much they get.

Players can start a match in three ways: in the skirmish menu, in the LAN lobby, or with a client such as the CnCNet client. A client writes the settings of the match into a [launch file](/formats/spawn-ini/).

To change units or other rules only for skirmish and multiplayer, use [`mplayer.ini`](/formats/multiplayer-rules/).

## Multiplayer maps

To add a map to the list in the skirmish menu and the LAN lobby, save it in the game folder with the extension `.MPR`:

```ini title="map file"
[Basic]
Name=No Name            ; string, up to 43 bytes, name in the list
Official=no             ; boolean, yes: can't be downloaded in LAN games

[Multiplay]
Description=            ; string, up to 43 bytes, replaces Name in the list
```

Always enter `Name` and `Official`, even if you want the default. Don't use commas in the name. Letters with accents have at least two bytes.

The map also needs [its size, a theater and starting positions](/systems/mission-settings/#multiplayer-maps). The picture in the menu comes from the sections `[Preview]` and `[PreviewPack]`, which a map editor can write. They have to be above `[Map]` in the file.

The map appears when the player opens the skirmish menu or the LAN lobby again, without a restart of the game. The list starts with the maps from [map packs](/systems/starting-forces/#map-packs). The `.MPR` files follow in the alphabetical order of their file names.

A client starts a map by its file name, so the map doesn't have to be in this list. Every player needs the same file, because the game doesn't download it in these matches.

### LAN games

In a LAN game, players who don't have the host's version of the map download it when the match starts:

```ini title="map file"
[Basic]
Official=no             ; boolean, yes: no download

[Digest]
1=                      ; string, up to 31 bytes, always set it
```

The game recognizes the version of a map by its file name, its size and the text in `[Digest]`. The download can replace an older version of the file. If your map editor doesn't write this section, add it with any text without a colon, and change the text in every new version. Without it, the other players download the map before every match, or can't play it with `Official=yes`.

Use a file name of at most 12 characters with the extension, such as `CANYON.MPR`. Longer names don't work reliably in LAN games. Uppercase and lowercase in the name have to be the same for all players.

### Map packs

A map pack adds several maps to the list. It is a file with the extension `.PKT` in the game folder:

```ini title="MYPACK.PKT"
[MultiMaps]
1=SOMEMAP               ; section below, one line for each map

[SOMEMAP]               ; the map file is SOMEMAP.MAP
Description=            ; string, up to 43 bytes, name in the list
```

Enter a `Description` without commas for every map. The names in the map files aren't used in the list.

The section has to have the same name as the map file, without `.MAP`. The `.MAP` files can be in the game folder or in a [MIX archive](/formats/mix/). The `.PKT` file itself can't be in an archive. Only `MISSIONS.PKT` and the one for Firestorm, `MULTI01.PKT`, can.

In LAN games, maps from a pack are never downloaded, so every player needs the pack. Put the [`[Digest]`](/systems/starting-forces/#lan-games) of these maps at the very end of the map file. If it isn't within the last 100 bytes, the other players can't join the match.

### Ignored settings

[Triggers](/systems/trigger-springing/), teams and [rules in the map](/systems/mission-settings/#rules-in-maps) work as in a mission. These settings have no effect in skirmish and multiplayer:

- `Player`, `SpeechSide` and `HomeCell` in `[Basic]`
- the settings of [mission houses](/systems/mission-settings/#mission-houses), such as `Credits`. Only [starting positions](/formats/scenario-objects/#spawn-houses) can have a few of them
- everything in `[SpecialFlags]`, except [`InitialVeteran`](/keys/initialveteran/). Some of these settings are [game options](/systems/starting-forces/#game-options) instead
- [movies](/systems/starting-forces/#movies), unless a client turns them on

## Starting positions

Everyone, including the AI, starts at one of the [waypoints](/systems/mission-settings/#waypoints) `0` to `7`:

```ini title="map file"
[Basic]
Official=no             ; boolean, yes: needs numbers without a gap

[Waypoints]
0=                      ; Y × 1000 + X, cell of the first position
1=                      ; the second position, and so on up to 7
```

Place one for each player that the map is for, and number them from `0` without a gap.

The first player gets a random position. Each of the others gets the free one that is farthest from those already taken, so two players start far apart. Only a client can let players choose their position. Then the others get what is left, in the same way.

A player without a position starts at a random place, normally with 8×8 open cells without Tiberium or other overlays, and far from the others. The skirmish menu doesn't start a map that has too few positions. The LAN lobby doesn't count the AI players, and a client may not check it. A match should have at most eight players, including the AI.

Leave enough open ground around each position for a base and the [starting units](/systems/starting-forces/#starting-units). If the random units don't fit within about 32 cells, the player starts with fewer of them.

## Game options

The skirmish menu and the LAN lobby have these options:

| Option | What it does |
| --- | --- |
| Credits | The money that everyone starts with. The AI can get [extra credits](/systems/difficulty/#skirmish-and-multiplayer) |
| Unit Count | Sets how many [random units](/systems/starting-forces/#starting-units) everyone starts with. It isn't the exact number |
| Tech Level | The highest [tech level](/systems/production/#tech-level) that players can build. The AI can go above it if the map has a [base plan](/systems/ai-base-building/) for it |
| AI Players | The number of AI players, up to 7 in skirmish and 6 in LAN games |
| AI Level | The [difficulty](/systems/difficulty/#skirmish-and-multiplayer) of all AI players |
| Game Speed | The [speed of the game](/systems/game-options/) |
| Bases | Everyone starts with an [MCV](/systems/starting-forces/#starting-units), and players without a base can get one [from a crate](/systems/crates/#money-and-vehicles) |
| Short Game | A player who has lost all buildings and MCVs [is normally defeated](/systems/leaving-a-match/#defeat), even with other units left |
| Crates | [Crates](/systems/crates/#random-crates) appear at random places on the map |
| Fog Of War | Hides the units in explored areas that the player [doesn't see at the moment](/systems/map-visibility/#fog-of-war) |
| Bridges Destroyable | Weapons can destroy [bridges](/systems/terrain/#bridges) |
| Re-Deployable MCV | Players can turn a Construction Yard [back into an MCV](/systems/deploying/#undeploying) |
| Multi Engineer | One engineer can't capture an undamaged building of another player, so it normally [takes several](/systems/capture/#multi-engineer) |
| Allies allowed (only in LAN games) | Players can make [alliances](/systems/chat/) during the match |
| Harvester Truce (only in LAN games) | Harvesters [can't be damaged or stolen](/systems/harvesting/#harvester-truce) |

Short Game needs Bases: if the player turns off Bases in the menu, Short Game is turned off too.

A client sets all of these in the [launch file](/formats/spawn-ini/), which also has options that the menus don't have. With `AutoDeployMCV=yes`, for example, the MCVs that everyone starts with deploy immediately if there is room.

### Default options

You can change what is selected when a player opens the skirmish menu or the LAN lobby for the first time:

```ini title="rules.ini"
[MultiplayerDefaults]
Money=3000              ; integer, credits, 2500 to MaxMoney
MaxMoney=10000          ; integer, credits, above 2500, most that can be chosen
UnitCount=10            ; integer, 1 to 10, Unit Count
TechLevel=10            ; integer, 1 to 10, Tech Level
Bases=yes               ; boolean, Bases
Crates=yes              ; boolean, Crates, leave it at yes
BridgeDestruction=yes   ; boolean, Bridges Destroyable
```

After that, the menus normally show the last options until the game is closed.

Enter these settings in `rules.ini` or [`mplayer.ini`](/formats/multiplayer-rules/), not in `firestrm.ini` or a map. There, only `MaxMoney` can change the menus, after the first match. Clients don't use them either: options that are missing in the [launch file](/formats/spawn-ini/) have their own defaults.

## Starting units

With the option Bases, everyone starts with an MCV, which is a vehicle from `BaseUnit`. The option Unit Count adds random vehicles and infantry:

```ini title="rules.ini"
[General]
BaseUnit=               ; list of UnitTypes, such as one MCV for each side

[SOMEUNIT]              ; UnitType or InfantryType
AllowedToStartInMultiplayer=yes ; boolean, can be a random unit
TechLevel=255           ; integer, up to the Tech Level of the match
Owner=                  ; list of countries that can get it
Cost=0                  ; integer, credits, set it above 0
```

```ini title="map file"
[SpecialFlags]
InitialVeteran=no       ; boolean, yes: random units are veterans or elite
```

The number of random units depends on their price. Everyone gets units until their total `Cost` is as high as this value:

```text
average = average Cost of all types with AllowedToStartInMultiplayer=yes
          that aren't in BaseUnit, rounded down
value   = average × Unit Count, or average × (Unit Count - 1) if everyone
          gets an MCV
```

Vehicles make up about two thirds of the value, and infantry makes up the rest. The last unit can go over the value. Allow some infantry for every country, or its players lose this third. Players of a country without vehicles get infantry for the whole value.

The MCV is placed on the [starting position](/systems/starting-forces/#starting-positions), or near it if there is no room. If there is none within 31 cells, the player gets no MCV. The random units normally stand at least 3 cells away, so that the MCV can deploy.

## AI players

The AI starts like the players, with the same options. Without Bases, it normally has no MCV and doesn't build a base. In the menus, AI players get a random [country](/systems/countries/) with [`Multiplay=yes`](/keys/multiplay/) and a random color.

What the AI does during the match depends on its [difficulty](/systems/difficulty/), its [base plan](/systems/ai-base-building/) and its [teams](/systems/ai-team-production/).

[Observers](/systems/observers/), which only a client can add, have no units and no starting position.

## Movies

Skirmish and multiplayer don't play the movies of a map, unless a client turns them on in the [launch file](/formats/spawn-ini/). Then these movies play:

- [`Intro`](/keys/intro/), [`Brief`](/keys/brief/) and [`Action`](/keys/action/#scope-scenarios) at the start of the match
- movies from [triggers](/mapping/actions/taction-play-movie/) and [teams](/mapping/missions/tmission-play-movie/), including those [on the radar](/mapping/actions/taction-play-ingame-movie/)
- a movie after the match and its [score screen](/systems/leaving-a-match/#score-screen), from [`Win`](/keys/win/) or [`Lose`](/keys/lose/)

In multiplayer, every player needs the setting in the launch file and the [movie file](/formats/vqa/). The match waits until a full-screen movie has ended for everyone. Keep movies short, because players who don't see the movie can [lose the connection](/systems/reconnect-dialog/) to the others while they wait.

To skip a full-screen movie during a multiplayer match, all players and observers have to press Escape. If somebody doesn't see the movie, it can't be skipped. In skirmish and after a match, each player can skip it alone.
