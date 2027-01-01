---
title: Countries and sides
summary: "How to add countries and sides, give a country bonuses, and what its side determines."
category: ai-teams
keys:
  - Airspeed
  - Armor
  - BuildTime
  - Color
  - Cost
  - Firepower
  - Groundspeed
  - Multiplay
  - MultiplayPassive
  - ROF
  - ScreenTextColor
  - Side
related:
  - type: format
    id: rules-registries
  - type: system
    id: production
  - type: system
    id: difficulty
  - type: system
    id: ai-base-building
  - type: system
    id: superweapons
  - type: system
    id: walls-and-gates
---

Players choose a country, and every country should belong to a side. Several countries can share one.

The country determines:

- which units and buildings the player can build, together with the factories ([`Owner`](/systems/production/#owners))
- the [bonuses](/systems/countries/#bonuses) in skirmish and multiplayer
- the color of its units and buildings in missions

Its side determines:

- the artwork of the sidebar and the messages of EVA, which come from the [archives of the side](/formats/mix/#side-archives)
- which [music](/systems/music/) is played, if a track is limited to certain sides
- the [survivors](/systems/destruction-and-debris/#survivor-types) of its vehicles, aircraft and buildings, and the [disguise](/systems/capture/#disguise) of its spies
- its [hunter-seeker](/systems/superweapons/#hunter-seekers)
- the power plants, walls and wall towers in the [base of the AI](/systems/ai-base-building/)

In a mission, a house can act as another country with [`ActsLike`](/keys/actslike/). Its survivors, disguises, hunter-seekers and the base of its AI then depend on the side of that country, but the sidebar, EVA and the music don't.

Countries and sides both have a section with their ID as the name. If a country and a side have the same ID, such as `GDI`, their settings are in the same section.

Add countries and sides to `rules.ini`, not only to `firestrm.ini` or a map. Players can't choose a country that is missing in `rules.ini`, and the sidebar and EVA ignore changes to `[Sides]` in the other files.

## New countries

A new country needs an entry in `[Houses]` and a section with its settings:

```ini title="rules.ini"
[Houses]
; after the original entries
4=SOMECOUNTRY           ; the next number

[SOMECOUNTRY]           ; country
Name=                   ; string, shown in the menus, default is the ID
Multiplay=no            ; boolean, yes: players can choose it
Side=                   ; side from [Sides], only needed if no side lists the country
Color=                  ; ColorScheme, for missions, default is the first one
```

1. Add it at the end of `[Houses]` and keep the four original countries first, because missions depend on [the order](/formats/rules-registries/#new-types). Don't use more than 32 countries.
2. Choose its side with `Side`, or add it to a side [in `[Sides]`](/formats/rules-registries/#sides).
3. Add it to the [`Owner`](/keys/owner/) of everything that it can build, without spaces: `Owner=GDI,SOMECOUNTRY`. Start with an MCV from [`BaseUnit`](/keys/baseunit/) and its Construction Yard. Otherwise, players may start with the MCV of another country. For other units at the start of a match, see [`AllowedToStartInMultiplayer`](/keys/allowedtostartinmultiplayer/).
4. The [AI](/systems/ai-base-building/) chooses its buildings from lists such as [`BuildPower`](/keys/buildpower/), [`BuildRefinery`](/keys/buildrefinery/), [`ConcreteWalls`](/keys/concretewalls/), [`EWGates`](/keys/ewgates/) and [`NSGates`](/keys/nsgates/). Add the country to the `Owner` of at least one building in each of them. If there are no walls or gates for the country, set [`AIBuildsWalls=no`](/keys/aibuildswalls/#scope-side) for its side.

## Bonuses

A country can be better or worse than others in skirmish and multiplayer games. **Missions ignore all of these settings:**

```ini title="rules.ini"
[SOMECOUNTRY]           ; country
Firepower=1             ; float, multiplier for damage, higher is stronger
Armor=1                 ; float, divides damage taken, higher is tougher
ROF=1                   ; float, time between shots, higher is slower
Groundspeed=1           ; float, vehicles and infantry, higher is faster
Airspeed=1              ; float, aircraft, higher is faster
Cost=1                  ; float, higher is more expensive
BuildTime=1             ; float, higher is slower
```

The bonuses apply to all units and buildings of the player. To make only the tanks of a country cheaper, for example, give it [tanks of its own](/systems/production/#owners).

Each value is multiplied by the same setting of the player's [difficulty level](/systems/difficulty/).

A captured building or unit has the bonuses of its new owner.

The units and buildings of `Neutral` and `Special` on a map have no bonuses.

## Neutral countries

A neutral country owns what belongs to no player on a map, such as buildings that players can capture:

```ini title="rules.ini"
[SOMECOUNTRY]           ; country
MultiplayPassive=no     ; boolean, has to be yes for a neutral country
```

In skirmish and multiplayer, nobody has to defeat a neutral country to win, and units normally don't attack it automatically. In all games, its AI doesn't build anything, but its units shoot back.

:::danger

Don't remove or rename the color `LightGrey`, or the game can crash. The countries `Neutral` and `Special` need `MultiplayPassive=yes`.

:::

The game always needs `Neutral` and `Special`. If a mod leaves one of them out of `[Houses]`, the game adds it as a neutral country.

On skirmish and multiplayer maps, use `Neutral`. Everyone is allied with `Special` there, so engineers can't capture its buildings. Other neutral countries are only useful in missions, because the game doesn't add them to a match.

## New sides

A new side needs an entry in `[Sides]` with its countries, and a section with its settings:

```ini title="rules.ini"
[Sides]
; after the original entries
SOMESIDE=SOMECOUNTRY    ; list of countries, no spaces after the commas

[SOMESIDE]              ; side
ScreenTextColor=255,255,255 ; RGB color, text at the end of a match
```

1. Add it at the end of `[Sides]`. The game uses the position of a side for its archives and [AI triggers](/mapping/ai-triggers/).
2. Set its [`HunterSeeker`](/keys/hunterseeker/#scope-side), or the superweapon launches nothing. For the [AI](/systems/ai-base-building/), set its power plants and [wall towers](/keys/aiwalltowers/). Older settings such as `GDIHunterSeeker` and `NodHunterSeeker` only work for the first two sides.
3. If its survivors and spies should be different from the other sides, set its [`Crew`, `Technician` and `Engineer`](/systems/destruction-and-debris/#survivor-types) and its [`Disguise`](/keys/disguise/#scope-side). Otherwise it uses those in `[General]`.
4. Add [archives](/formats/mix/#side-archives) for its sidebar and EVA, with the position of the side in their names. The original game has four sides, so the first new one uses `SIDEC05.MIX` and `SPEECH05.MIX`. If one of them is missing, the side uses that archive of the first side.
5. If its menus should look different during a game, add a [style sheet](/systems/ui-files/#sides). It is only used together with the side's own sidebar archive.

In skirmish and multiplayer, a new side normally has the loading screens of the first side. In the LAN lobby, its players have the same icon as Nod.
