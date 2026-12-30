---
title: Campaigns
summary: "How to add a campaign, put its missions in order, take money into the next mission, and show movies and briefings."
category: maps-scenarios
keys:
  - Action
  - AltNextScenario
  - Brief
  - CarryOverCap
  - CarryOverMoney
  - CD
  - Description
  - EndOfGame
  - FinalMovie
  - Intro
  - Lose
  - NextScenario
  - OneTimeOnly
  - PostScore
  - PreMapSelect
  - RequiredAddon
  - Scenario
  - SkipMapSelect
  - TimerInherit
  - Win
related:
  - type: format
    id: mapsel-ini
  - type: format
    id: vqa
  - type: system
    id: mission-settings
  - type: system
    id: trigger-springing
  - type: system
    id: difficulty
  - type: system
    id: starting-forces
  - type: action
    id: TACTION_WIN
  - type: action
    id: TACTION_LOSE
  - type: action
    id: TACTION_SET_GLOBAL
  - type: event
    id: TEVENT_GLOBAL_SET
---

A campaign is a series of missions that the player starts from the menu. To add one:

1. Enter the campaign and its first mission in a [battle file](/systems/campaign-progression/#new-campaigns).
2. In `mapsel.ini`, specify which missions [can follow each other](/systems/campaign-progression/#mission-order).
3. Mark the [last mission](/systems/campaign-progression/#last-mission) in its map.

Money, the mission timer and global variables can [carry over](/systems/campaign-progression/#carry-over) into the next mission. Units can't, but there is [another way](/systems/campaign-progression/#units) to bring them back.

## New campaigns

These settings add a campaign to the menu:

```ini title="battle.ini"
[Battles]
1=SOMECAMPAIGN          ; the numbers only have to differ

[SOMECAMPAIGN]          ; upper and lower case as above, at most 24 characters
Scenario=               ; filename with .MAP, first mission, required
Description=            ; string, name in the menu, default is SOMECAMPAIGN
RequiredAddon=0         ; integer, 0: base game, 1: Firestorm, -1: Firestorm
CD=-1                   ; integer, picks the first movie and loading screen
FinalMovie=             ; VQType, plays before the credits
```

You can also use a file of your own, such as `battlemod.ini`. The game reads all loose files that match `battle*.ini`, in alphabetical order. After them, it reads `battle.ini` if there is only a copy in an archive, and `battlefs.ini` always comes last. If several files contain the same campaign, the settings in the later file replace the ones in the earlier file, and all others stay.

The menu lists the campaigns in the order in which the game finds them. Saved games and [launch files](/formats/spawn-ini/#campaign-missions) contain the position of the campaign in this order, so add new ones at the end if you can.

A campaign for Firestorm needs `RequiredAddon=1` or `-1` here and [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/) in the map of every mission. A mission without it is played without Firestorm. If the map of the next mission is missing, the campaign can't be continued or the game crashes, so test all branches.

## Mission order

After winning a mission, the player normally chooses the next one on the map selection screen. Which missions are offered there is set in `mapsel.ini`, or in `mapsel01.ini` after a mission with [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/). In this example, the first mission leads to one of two others:

```ini title="mapsel.ini"
[GDI]                   ; country of the player
Anims=MYANIMS           ; section with palette and animations
1=STAGE1                ; the first mission of the campaign
2=STAGE2A
3=STAGE2B

[STAGE1]                ; also needs MapVQ and ClickMap
Scenario=MYMAP1.MAP
1=STAGE2A               ; the missions that can follow
2=STAGE2B

[STAGE2A]
Scenario=MYMAP2A.MAP

[STAGE2B]
Scenario=MYMAP2B.MAP
```

Each country has a list of stages, normally one for each mission. The numbered entries of a stage are the stages that can follow it. The country is the one that the player had in the mission just won, from [`Player`](/keys/player/) in its map. The [movie, the click map and the sounds](/formats/mapsel-ini/#map-selection) of the map selection are set in the same file.

**Every campaign begins at the first stage of the list.** So two campaigns with the same country in the same file also have the same choices after their first mission. If you want to add a campaign without replacing the original one, give its player a [new country](/systems/countries/#new-countries) with its own list.

If the map selection doesn't appear after a win and the same mission starts again, a setting or a file is missing. The debug log normally [shows which one](/formats/mapsel-ini/#errors).

### Fixed order

A mission can also lead directly to the next one, without the map selection:

```ini title="map file"
[Basic]
SkipMapSelect=no        ; boolean, yes: goes directly to the next map
NextScenario=           ; filename with .MAP, map of the next mission
AltNextScenario=        ; filename with .MAP, if global variable 1 is set
```

With `AltNextScenario`, the campaign can branch depending on what the player did. A trigger sets global variable `1` with the action [Global Set](/mapping/actions/taction-set-global/). Global variables are counted from `0`, so this is the second one. It stays set in later missions until a trigger [clears it](/mapping/actions/taction-clear-global/). Later missions that don't branch then need the same map in `NextScenario` and `AltNextScenario`.

The next mission also has to be in [`mapsel.ini`](/systems/campaign-progression/#mission-order), among those that can follow the current one. If it isn't, the game says "Unable to initiate Map Selection!" and loads the first mission of the campaign again. If a [launch file](/formats/spawn-ini/#campaign-missions) started the mission without a campaign, the game ends instead. But the stages only need `Scenario` and the numbered entries there, not the settings for pictures and sounds.

### Last mission

The campaign ends after a mission in which one of these settings is `yes`. Without them, the campaign goes on after it.

```ini title="map file"
[Basic]
EndOfGame=no            ; boolean, yes: final movie and credits, then the menu
OneTimeOnly=no          ; boolean, yes: back to the menu without them
```

`EndOfGame=yes` is for the last mission of a campaign. It shows the [`FinalMovie`](/keys/finalmovie/) of the campaign and then the credits. `OneTimeOnly=yes` is for a single mission that isn't part of a campaign. In both cases, the score screen and the movies after a win come first.

### Losing and restarting

After a loss, the game asks whether to play the mission again. If the player does that or restarts from the menu, the mission begins with the same money, global variables and timer as the first time. The movies and the briefing at the start are left out, but the player chooses the units for the [dropships](/keys/startingdropships/) again.

### Mission number

The game counts the missions of a campaign. The first one is normally `1`, and the number goes up by one when the campaign goes on to the next mission. If the player finishes a campaign and starts another one right after it, the count goes on from there. The introduction of the campaign only plays with the number `1`, and two settings depend on the number:

- It is the default [`TechLevel`](/keys/techlevel/#scope-house-per-scenario) of all houses in the map. Set `TechLevel` for every house, or it changes with the number of missions that the player has won.
- A music track with [`Scenario=3`](/keys/scenario/#scope-themes) is only in the playlist from the third mission on.

### Testing

With a [launch file](/formats/spawn-ini/#campaign-missions), you can start any mission directly and choose which global variables are set. The mission number is then `1`. A win leads to the missions that follow this one in `mapsel.ini`. If several stages have the same map, the game uses the first of them. The introduction of the campaign isn't played if `CampaignID` is `-1`.

After you have changed a map, leave the mission and start it again from the main menu or the launch file. "Restart" in the menu of the mission normally still uses the old version.

## Carry-over

The player can take money and the mission timer into the next mission. The settings for this are in the map of the next mission, not of the one before:

```ini title="map file"
[Basic]
CarryOverMoney=0        ; float, 0 to 1, or a percentage such as 50%
CarryOverCap=0          ; integer, credits, most that carries over, -1: no limit
TimerInherit=no         ; boolean, yes: the mission timer continues
```

For money, always set both `CarryOverMoney` and `CarryOverCap`, or nothing carries over. `CarryOverMoney` is a share of the credits and the stored Tiberium that the player had at the end of the last mission. This money is added to what the player's house gets in the new map.

### Global variables

All 50 global variables always carry over, without any setting. The first two have a special purpose: `0` chooses the [starting view](/systems/mission-settings/#starting-view) of a mission and `1` the [next mission](/systems/campaign-progression/#mission-order), so use the others for everything else. A trigger can use the event [Global is set](/mapping/events/tevent-global-set/) to check what happened in an earlier mission. Local variables don't carry over.

### Units

Units and buildings never carry over. If a unit should come back in the next mission, use a global variable:

1. Near the end of the first mission, a trigger sets the variable if the unit has survived.
2. In the next mission, a trigger with the event [Global is set](/mapping/events/tevent-global-set/) brings in the unit as a [reinforcement](/mapping/actions/taction-reinforcements/).

If you set the variable earlier, clear it when the unit is destroyed.

## Movies

A mission can show movies at the start and at the end:

```ini title="map file"
[Basic]
Intro=                  ; VQType, at the start of the mission
Brief=                  ; VQType, after Intro
Action=                 ; VQType, last one before the mission begins
Win=                    ; VQType, after a win
PostScore=              ; VQType, after the score screen
PreMapSelect=           ; VQType, after PostScore
Lose=                   ; VQType, after a loss
```

Enter the name from the [`[Movies]` list](/formats/vqa/#registering-a-movie), without the extension. The file has to be in a [MIX archive](/formats/mix/), because the game doesn't play loose movies. If a movie is missing, the game goes on without it.

The player can skip these movies with Escape. In skirmish and multiplayer, `PostScore` and `PreMapSelect` never play, and the others only if a client [turns them on](/systems/starting-forces/#movies).

To show a movie during a mission, use the trigger action [Play Movie](/mapping/actions/taction-play-movie/) or, for the radar, [Play Ingame Movie](/mapping/actions/taction-play-ingame-movie/). A team can do it with [Play movie](/mapping/missions/tmission-play-movie/).

### Order

At the start of a mission:

1. If the mission number is `1`, the movie of the campaign from [`CD`](/keys/cd/), before the loading screen
2. `Intro`
3. `Brief`, or the [objectives screen](/systems/campaign-progression/#briefing-text) if there is no such movie
4. The selection of units for the dropships, if [`StartingDropships`](/keys/startingdropships/) is above `0`
5. `Action`

After a win:

1. `Win`
2. The score screen, unless the map has [`SkipScore=yes`](/keys/skipscore/)
3. `PostScore`
4. `PreMapSelect`
5. The map selection, the [next mission](/systems/campaign-progression/#fixed-order) or the [end of the campaign](/systems/campaign-progression/#last-mission)

After a loss, `Lose` plays, and then the game asks whether to play the mission again.

### Briefing text

The objectives screen shows the text of the briefing. It appears at the start of a mission without a `Brief` movie, and the player can open it later from the menu. With a `Brief` movie, it has a button that plays the movie again. Write the briefing even if the mission has a movie, or the screen will be empty:

```ini title="map file"
[Briefing]
1=Nod has built a base in this sector.@@
2=Objective One: Build a Tiberium Refinery.@
3=Objective Two: Destroy the base.
```

The lines are joined into one text of up to 1023 characters, with spaces between them. [`@`](/formats/ini-syntax/#line-breaks-in-text) starts a new line.

The text can also be in `mission.ini`, or in `mission1.ini` for maps with [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/). In a campaign, it then replaces the text in the map:

```ini title="mission.ini"
[MYMAP1.MAP]            ; the map file of the mission, all in capitals
Name=First Contact      ; string, replaces the name in the map
Briefing=MYTEXT         ; name of the section below, at most 31 characters

[MYTEXT]
1=Nod has built a base in this sector.
```

If the map is in a folder, the name of the section needs it too, such as `[MAPS/MISSIONS/MYMAP1.MAP]`.
