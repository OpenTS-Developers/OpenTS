---
format_id: ui-ini
title: UI.INI
summary: Sets the look of action lines and sighting lasers, and the positions of health bars and control group numbers.
kind: file
source_files:
  - code/uicontrol.cpp
  - code/init.cpp
filenames:
  - UI.INI
key_scopes:
  - file: ui.ini
    section:
      kind: literal
      name: Ingame
  - file: ui.ini
    section:
      kind: literal
      name: Pips
related:
  - type: system
    id: action-lines
  - type: format
    id: opents-ini
  - type: using
    id: configuration-files
---

`ui.ini` is optional. If your mod doesn't have it yet, create the file with only the settings that you want to change. This one shows action lines for as long as a unit is selected, makes the lines to targets thicker, and moves the control group numbers of vehicles with pips up:

```ini title="ui.ini"
[Ingame]
AlwaysShowActionLines=yes
TargetLineThick=yes

[Pips]
UnitWithPipGroupNumberOffset=-4,-15
```

## Lines and health bars

These settings belong in `[Ingame]`. [Action lines](/systems/action-lines/) explains the lines, and [Selection](/systems/band-selection/#health-bars) the health bars.

| Settings | What they change |
| --- | --- |
| [`AlwaysShowActionLines`](/keys/alwaysshowactionlines/) | How long the lines of selected units are visible |
| [`MovementLineColor`](/keys/movementlinecolor/), [`MovementLineDashed`](/keys/movementlinedashed/), [`MovementLineThick`](/keys/movementlinethick/), [`MovementLineDropShadow`](/keys/movementlinedropshadow/), [`MovementLineDropShadowColor`](/keys/movementlinedropshadowcolor/) | Lines from selected units to their destinations |
| [`ShowNavComQueueLines`](/keys/shownavcomqueuelines/), [`NavComQueueLineColor`](/keys/navcomqueuelinecolor/), [`NavComQueueLineDashed`](/keys/navcomqueuelinedashed/), [`NavComQueueLineThick`](/keys/navcomqueuelinethick/), [`NavComQueueLineDropShadow`](/keys/navcomqueuelinedropshadow/), [`NavComQueueLineDropShadowColor`](/keys/navcomqueuelinedropshadowcolor/) | Lines between queued destinations |
| [`TargetLineColor`](/keys/targetlinecolor/), [`TargetLineDashed`](/keys/targetlinedashed/), [`TargetLineThick`](/keys/targetlinethick/), [`TargetLineDropShadow`](/keys/targetlinedropshadow/), [`TargetLineDropShadowColor`](/keys/targetlinedropshadowcolor/) | Lines from selected units to their targets |
| [`TargetLaserTime`](/keys/targetlasertime/), [`TargetLaserColor`](/keys/targetlasercolor/), [`TargetLaserDashed`](/keys/targetlaserdashed/), [`TargetLaserThick`](/keys/targetlaserthick/), [`TargetLaserDropShadow`](/keys/targetlaserdropshadow/), [`TargetLaserDropShadowColor`](/keys/targetlaserdropshadowcolor/) | Sighting lasers of vehicles |
| [`InfantryHealthBarPos`](/keys/infantryhealthbarpos/) | Position of the health bar of infantry |
| [`UnitHealthBarPos`](/keys/unithealthbarpos/) | Position of the health bar of vehicles and aircraft |

Two settings for the lines are in other files: [`UnitActionLines`](/keys/unitactionlines/) in `sun.ini` and [`TargetLaser`](/keys/targetlaser/) in `rules.ini`.

## Control group numbers

These settings belong in `[Pips]`. They set the position of the control group number, which [Selection](/systems/band-selection/#group-numbers) explains.

| Selected | Without pips | With pips |
| --- | --- | --- |
| Vehicle | [`UnitGroupNumberOffset`](/keys/unitgroupnumberoffset/) | [`UnitWithPipGroupNumberOffset`](/keys/unitwithpipgroupnumberoffset/) |
| Infantry | [`InfantryGroupNumberOffset`](/keys/infantrygroupnumberoffset/) | [`InfantryWithPipGroupNumberOffset`](/keys/infantrywithpipgroupnumberoffset/) |
| Aircraft | [`AircraftGroupNumberOffset`](/keys/aircraftgroupnumberoffset/) | [`AircraftWithPipGroupNumberOffset`](/keys/aircraftwithpipgroupnumberoffset/) |
| Building | [`BuildingGroupNumberOffset`](/keys/buildinggroupnumberoffset/) | [`BuildingWithPipGroupNumberOffset`](/keys/buildingwithpipgroupnumberoffset/) |

## Finding the file

The file can be loose or in a [MIX archive](/formats/mix/#search-order). The game only uses the first copy that it finds, and a loose one comes before all archives. You can give the file another name with `UI` under [`[Files]` in `opents.ini`](/formats/opents-ini/#the-files-it-reads).

The game reads the file when it starts, and again each time a map or a saved game is loaded. So you can test a change without restarting the game.

### Sides

To use different settings for each side, put a `ui.ini` into the [archive of each side](/formats/mix/#side-archives), such as `SIDEC01.MIX`. The game then uses the file for the player's side.

- Write all settings that you need into each of these files. The game doesn't combine them with another `ui.ini`, and a setting that is missing has its default.
- Don't put a copy into the game's folders, `PATCH.MIX`, `PCACHE.MIX`, or an `EXPAND` or `ECACHE` archive. It would be used for all sides instead.
