---
format_id: mapsel-ini
title: MAPSEL.INI
summary: Sets which campaign missions can follow each other, and the movies, click maps, texts and sounds of the map selection.
kind: file
filenames:
  - MAPSEL.INI
  - MAPSEL01.INI
source_files:
  - code/mschoice.cpp
  - code/mapsel.cpp
related:
  - type: system
    id: campaign-progression
  - type: format
    id: vqa
  - type: format
    id: aud
---

After the player wins a mission, `mapsel.ini` determines which missions can come next and what the map selection looks like. [`SkipMapSelect=yes`](/keys/skipmapselect/) skips the map selection, but the next mission still has to be in this file. After a mission with [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/), the game uses `mapsel01.ini` instead, which has the same format.

The game reads the file each time it chooses the next mission, so you can change it without restarting the game.

This is how the original GDI campaign goes on after its second mission:

```ini title="mapsel.ini"
[GDI]
Anims=Anims
Sounds=GDISFX
1=GDI01
2=GDI02
3=GDI03
4=GDI04
5=GDI05

[GDI02]
Scenario=GDI2A.MAP
Description=769         ; number of a text in the string table
VoiceOver=GDI-02.AUD
MapVQ=GDIMAP01.VQA
Overlays=RG03AB.SHP,RN03AB.SHP
Targets=2,290,88,218,108
ClickMap=GDICLK01.PCX
3=GDI04                 ; color 3 on the click map
4=GDI05                 ; color 4 on the click map

[GDISFX]
Overlay=GSWEEP.AUD,60
TargetFlyIn=BESTBOX.AUD,75
EnterRegion=EFFICIEN.AUD,40

[Anims]
TextRect=92,322,332,78
Palette=MapSel.pal
1=SMLOGO.SHP,16,322,5
2=GLOBE.SHP,545,168,5
```

After the player has won `GDI2A.MAP`, the movie `GDIMAP01.VQA` plays. Then two markers appear, at 290,88 and 218,108. A click on the region with color `3` leads to the mission of `[GDI04]`, and color `4` leads to `[GDI05]`.

## Countries

Each country has a section with the list of its stages. The game uses the section of the country that the player had in the mission just won, from [`Player`](/keys/player/) in its map.

| Setting | What to enter |
| --- | --- |
| `1` to `100` | Section of a stage. The list ends at the first missing number |
| `Anims` | Section with the [text area, palette and animations](/formats/mapsel-ini/#text-area-and-animations), required for the map selection |
| `Sounds` | Section with the [sounds](/formats/mapsel-ini/#sounds). Without it, there are none |

- Write the name of the section as in the list of countries in `rules.ini`, with the same upper and lower case.
- The first entry has to be the first mission. A new campaign always begins at this stage.
- If a [launch file](/formats/spawn-ini/#campaign-missions) starts a mission, the game uses the first stage in the list with this map in `Scenario`. The folder doesn't matter here. If there is none, it uses the first entry.
- Every stage that can follow another one has to be in the list, or the game crashes when the player clicks it.
- Add new stages at the end. The game saves the position of the current stage in the list, so inserting or moving a stage makes older saved games resume at the wrong stage.
- If the player gets another country in the next mission, or a base game mission leads to a Firestorm mission, the game looks for the same position in the list of the other country or in `mapsel01.ini`. Both lists then need the same order.

## Stages

A stage stands for one mission. If the campaign should go on differently depending on how the player got to a mission, make several stages with the same `Scenario`.

These settings describe the stage as a choice, while the cursor is on the region that leads to it:

| Setting | What to enter |
| --- | --- |
| `Scenario` | Map file of the mission, with the extension and the folder if it has one. Required |
| `Description` | Number of a text in the game's string table, or the name of a section with the text |
| `VoiceOver` | `.AUD` file. It starts half a second after the cursor has entered the region, and fades out when the cursor moves to another one |

`Description` can't contain the text itself. For a text of your own, enter the name of a new section, which has to start with a letter. Its lines are joined with spaces, up to 1023 characters, and [`@`](/formats/ini-syntax/#line-breaks-in-text) starts a new line:

```ini title="mapsel.ini"
[STAGE2]
Scenario=MYMAP2.MAP
Description=STAGE2TEXT

[STAGE2TEXT]
1=Destroy the Nod base
2=near the river.
```

### Map selection

These settings are for the map selection that appears after the player has won the mission of this stage:

| Setting | What to enter |
| --- | --- |
| `MapVQ` | [VQA movie](/formats/vqa/) at the beginning, with the extension. The last frame stays on the screen, or a picture with the same name such as `GDIMAP01.PCX`, if there is one. Without this setting, there is no map selection, and the same mission starts again. If a [launch file](/formats/spawn-ini/#campaign-missions) started it without a campaign, the game ends instead |
| `ClickMap` | `.PCX` file with 256 colors, with a different color for each region that the player can click. Required |
| `0` to `255` | Section of the stage that this color of the click map leads to. A color without a setting can't be clicked |
| `Targets` | `<number of markers>,<x>,<y>,<x>,<y>` and so on, with the center of each marker |
| `Overlays` | One or two `.SHP` files whose first frame appears over the last frame of the movie, one after the other. No space after the comma |
| `Text1` to `Text7` | `<x>,<y>,<delay>,<text>`, a text that appears during the movie |

- All pictures and positions belong to an area of 640×400 pixels in the center of the screen. Make the movie exactly this size, because the game doesn't scale it. The player can't skip it, so keep it short.
- At least one color has to lead to a stage. The player can only leave the map selection by clicking a region.
- Use color `0` for the background, or `MouseOnMap` and `MouseOffMap` play at the wrong time.
- The first marker belongs to the lowest color that leads to a stage, the second to the next one, and so on. Don't enter more markers than there are choices. A choice without a marker works too.
- If two colors lead to the same stage, only the marker of the lower one changes when the cursor is on the region. With `SkipMapSelect=yes`, if several stages have the same `Scenario`, the lowest color is used.
- The delay of a text is in units of 16 milliseconds, from the start of the map selection. The text ends at its first comma, and `@` starts a new line. If `<x>` is the left edge of [`TextRect`](/formats/mapsel-ini/#text-area-and-animations), the text is centered in this area. Keep it inside the area, or parts of it can be missing.

The last mission doesn't need these settings. It needs [`EndOfGame=yes`](/keys/endofgame/) in its map instead.

## Text area and animations

This is the section whose name you enter in `Anims`:

| Setting | What to enter |
| --- | --- |
| `TextRect` | `<x>,<y>,<width>,<height>`, area for the descriptions, by default `0,0,640,400` |
| `Palette` | `.PAL` file for the animations and markers. Required |
| `1` to `100` | `<file>,<x>,<y>,<delay>`, an `.SHP` animation that repeats all the time. The delay between two frames is in units of 16 milliseconds. The list ends at the first missing number |

Three more files have fixed names:

| File | Contents |
| --- | --- |
| `MSOVRLY.PAL` | Palette of the overlays. The file is required even if there are no overlays |
| `TARGET1.SHP` | Marker while it appears |
| `TARGET2.SHP` | Marker afterward. Frames `0` to `31` repeat until the cursor is on the region, then the frames from `32` to the end |

## Sounds

This is the section whose name you enter in `Sounds`. Each line is `<event>=<file>,<volume>`, such as `Click=BLEEP1.AUD,50`. The volume is from `0` to `100` and can be left out, which means `100`. An event without a line is silent.

| Event | When the sound plays |
| --- | --- |
| `Overlay` | An overlay appears |
| `TargetFlyIn` | A marker appears |
| `EnterRegion` | The cursor moves onto a region that can be clicked |
| `ExitRegion` | The cursor leaves this region |
| `MouseOnMap` | The cursor moves from color `0` of the click map to another color |
| `MouseOffMap` | The cursor moves to color `0` |
| `Click` | The player clicks a region that leads to a stage |

`ClickRegion` in the original files has no effect.

The music is the [track](/formats/theme-ini/) `MAPS`, or `FSMAP` after a mission with `RequiredAddOn=1`. Without this track, there is no music.

## Errors

If the map selection can't be shown, the game says "Unable to initiate Map Selection!" and starts the same mission again. A mission that a launch file started with a `CampaignID` of `-1` ends the game instead. The [debug log](/using/debug-logging/) contains one of these lines:

| Line in the debug log | What is wrong |
| --- | --- |
| `Failed to load MAPSEL.INI` | `mapsel.ini` is missing, or `mapsel01.ini` after a mission with `RequiredAddOn=1` |
| `MapSelect: There isn't any stages!` | The country has no section, or the section has no `1` |
| `MapSelect: Invalid stage!` | The list of the country is shorter than the position of the current stage |
| `MapSelect: Unable to create animation drawer!` | The file from `Palette` is missing, or `Anims` or `Palette` isn't set |
| `MapSelect: Unable to create overlay drawer!` | `MSOVRLY.PAL` is missing |
| `MapSelect: Unable to create clickmap!` | The file from `ClickMap` is missing |

The lines `MapSelect: House` and `MapSelect: Stage:` show the country and the stage that the game uses.

With `SkipMapSelect=yes`, the same message also appears if the next mission isn't one of the choices. The first mission of the campaign is then loaded again. The movie, palettes and click map don't matter in this case.

The movie has to be in a [MIX archive](/formats/vqa/#finding-the-file). All other files can also be loose.
