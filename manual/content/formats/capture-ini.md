---
format_id: capture-ini
title: Map capture description
summary: An INI file for a PNG picture of a map, with settings for the area, the shroud, the players and the time at which it is drawn.
kind: file
source_files:
- code/mapcapture.cpp
- code/headless.cpp
filenames:
- '*.INI'
related:
- type: format
  id: ini-syntax
- type: format
  id: spawn-ini
- type: command
  id: launch:capture
- type: command
  id: launch:capture-map
---

The game can draw a map as a PNG picture without a window, for example for the map list of a client. This INI file says which map it draws and how. The game reads it if it is started with [`-CAPTURE=<file>`](/using/command-line/#capture), or with a [launch request](/formats/launch-request/#capture) that has a `description_path`. It draws the map and exits.

This is enough for a picture with the default settings:

```ini title="mymap-picture.ini"
[Capture]
Map=mymap.map
Output=mymap.png
```

```text title="Command Prompt"
Game.exe -CAPTURE=mymap-picture.ini
```

The INI file can have any name. A relative path in `-CAPTURE=` starts at the game's folder, which is the one with `Game.exe`. For a single picture with these defaults, [`-CAPTUREMAP`](/using/command-line/#capture-map) and [`-CAPTUREOUT`](/using/command-line/#capture-output) do the same without a file.

## Settings

All of them are in `[Capture]`:

| Setting | Values | Default | Effect |
| --- | --- | --- | --- |
| `Map` | File name or path, up to 259 bytes | Required | The map to draw, with its extension |
| `Output` | File name or path, up to 259 bytes | Required | The PNG file to write. A relative path starts at the folder of the INI file. The folder has to exist, and an old file is overwritten |
| `Area` | `Local` or `Full` | `Local` | `Local` draws the playable area ([`LocalSize`](/keys/localsize/)), `Full` the whole map |
| `Shroud` | `None` or `Player` | `None` | `None` shows everything. `Player` shows only what the [player](/formats/capture-ini/#players) has explored |
| `Seats` | `Observer` or `Listed` | `Observer` | `Listed` adds [players](/formats/capture-ini/#players) to a multiplayer map. Has no effect on a mission |
| `Frames` | `0` to 2,147,483,647 | `0` | Number of frames that the game runs before it draws the map |

The names of the values aren't case-sensitive. An empty setting is treated as missing. The game stops with an error if `Map` or `Output` is missing, if a value isn't in the table, or if `Frames` is negative. It ignores unknown settings. `Frames` can also be a hexadecimal number such as `$1E`. Text that isn't a number is treated as `0`, and paths longer than 259 bytes are cut off after 259 bytes.

If `Map` is only a file name, the game looks for it in the user folder from [`-USERDIR`](/using/command-line/#user-directory) first, then in its own folder and [all other places](/formats/opents-ini/#the-order-files-are-searched-for-in), including the MIX files. A relative path with a folder starts at the game's folder and not at that of the INI file. A full path also works.

With `Frames` at `0`, the picture shows the map as it is when it has just been loaded. With a higher number, triggers and the AI are active first, units can move and Tiberium can grow. This runs as fast as the computer can, and doesn't stop when somebody wins or loses.

## Picture

The size depends on the area and can't be changed:

```text
width in pixels  = 48 × width of the area in cells
height in pixels = 24 × height of the area in cells + 108
```

For both values of `Area`, the game leaves out at least 2 cells at the left, upper and right edges of the map and 6 at the lower one. The size of the area that remains is in the debug log, in the line that begins with `MapCapture: wrote`.

`Area=Full` also makes the whole map the playable area while the `Frames` run, so units outside `LocalSize` take part.

The map has its own [lighting](/systems/lighting/#map-lighting). There is no sidebar, cursor or text in the picture. By default, the random numbers begin with the seed `1`, so `Frames` runs in the same way each time with the same version and files. For another result, use `Seats=Listed` and set `Seed` in `[Settings]` to a number other than `0`. The option `-SEED` has no effect.

The game first generates a [random map](/systems/map-generation/). For a map file with [`RandomMap=yes`](/keys/randommap/), it uses the same random numbers as for the capture. A `.SED` file other than `RandMap.Sed` has to be in `Saved Games`, and there has to be another copy in the game's folder. The game only checks whether this copy exists, and uses the one in `Saved Games`.

If Firestorm is installed, multiplayer maps are drawn with it. To turn it off, use `Seats=Listed` and `Firestorm=no` in `[Settings]`. For a mission, [`RequiredAddOn`](/keys/requiredaddon-scenarios/) in the map determines this. Without the setting, it is drawn without Firestorm, and a mission for Firestorm can't be drawn without it.

### Missions

The game draws a map as a mission if [`Player`](/keys/player/) in its `[Basic]` section is a house from its `[Houses]` list, but not `Neutral` or `Special`. The picture then shows the units and buildings of all houses, `Seats` has no effect, and the difficulty is normal. `Shroud=Player` shows what the house from `Player` has explored.

For a mission, keep the order of the countries in `[Houses]`. If the countries are in a different order or the list is shorter than in the rules, the game can crash.

If a multiplayer map also has a `Player` like this, set `MultiplayerOnly=yes` in its `[Basic]` section. Then it isn't drawn as a mission.

## Players

With `Seats=Observer`, a multiplayer map has no players. There are no starting units, no random crates and no fog. Of the units and buildings on the map, the picture only shows those of `Neutral` and `Special`. The others are missing, because their country has no player.

`Seats=Listed` starts the map with players, as in a skirmish. It also shows units and buildings on the map if a player has their country. The players are in the same INI file, in the sections of [`spawn.ini`](/formats/spawn-ini/):

```ini title="mymap-start.ini"
[Capture]
Map=mymap.map
Output=mymap-start.png
Seats=Listed
Shroud=Player
Frames=30

[Settings]
Name=Anna
Side=0                  ; first country in the rules
Color=0                 ; first color in the menu
AIPlayers=1
Bases=yes
UnitCount=5

[SpawnLocations]
Multi1=0                ; Anna
Multi2=1                ; AI
```

This picture shows what Anna can see at the start, with an MCV and the starting units.

| Section | What the game uses for the picture |
| --- | --- |
| `[Settings]` | `Name`, `Side` and `Color` of the player for whom the picture is drawn, and `Bases`, `Credits`, `Crates`, `UnitCount`, `AIPlayers`, `AIDifficulty`, `FogOfWar`, `TechLevel`, `Firestorm` and `Seed` |
| `[Other1]` to `[Other7]` | `Name`, `Side` and `Color` of other human players |
| `[HouseCountries]`, `[HouseColors]`, `[HouseHandicaps]` | Country, color and difficulty of the AI players |
| `[SpawnLocations]` | Starting positions |
| `[IsSpectator]` | Observers |
| `[Multi1_Alliances]` to `[Multi8_Alliances]` | Alliances |

- **Colors are different from `spawn.ini`.** `Color` and `[HouseColors]` are numbers from `0` to `7` here, for the eight colors in the menu. They are the entries `1`, `10`, `23`, `36`, `13`, `27`, `19` and `16` of `[Colors]`, in this order and counted from `0`. A higher number is an error.
- `Side` and `Color` are random if they are missing or `-1`.
- The map needs a starting position for each player. Without enough of them, the game can stop reacting.
- There has to be at least one human player. Nobody gives orders to the units of human players, but these units still guard and return fire, and triggers can move them.
- Two or more human players need different names. A single one without a `Name` is called "Player".
- Without `[Settings]`, the picture is drawn for the human player with the lowest `Color`. A missing or random color is the lowest, and if two are the same, the name that comes first in the alphabet is used.
- `AIPlayers` can't be higher than the number of free places, which is 8 minus the human players.
- Other settings from `spawn.ini` have no effect. But if a value of a game option isn't allowed, such as `GameSpeed=9`, there is no picture either. The network settings aren't checked. Don't copy `LoadSaveGame=yes`, or the game stops with an error.
- Don't set `IsSinglePlayer=yes` with `Seats=Listed`. The game then skips most checks of the players, and wrong numbers can crash it.

`Shroud=Player` on a multiplayer map needs `Seats=Listed`, and the player in `[Settings]` can't be an observer. The [fog of war](/systems/map-visibility/#fog-of-war) is only in the picture if `FogOfWar=yes` is in `[Settings]` too.

## Result

The game shows no window and no messages, and plays no sound. It also works while another copy of the game is running, and without a graphics card. When the process has ended, the exit code is `0` if the picture was written and `1` if there was an error or a crash.

There is one exception: without `Language.dll`, the game shows an error message and waits until it is closed. The exit code is then `0`, but there is no picture. So delete an old picture first, and then check that the new file exists. If there was an error, the old picture can be deleted or still be there.

The Command Prompt and PowerShell don't wait until the game has exited. In a batch file, use `start /wait`:

```bat title="picture.bat"
del mymap.png
start "" /wait Game.exe -CAPTURE=mymap-picture.ini
if not exist mymap.png echo There is no picture.
```

The reason for an error is in the [debug log](/using/debug-logging/), normally after `MapCapture:`. It is also shown in the Command Prompt from which the game was started, but can't be redirected to a file. After a [launch request](/formats/launch-request/#result-file), it is normally in the result file.

| Error | What to do |
| --- | --- |
| `The capture description <file> was not found.` | Check the path in `-CAPTURE=`. A relative one starts at the game's folder |
| `[Capture] needs both Map= and Output=.` | Set both |
| `[Capture] <setting>=<value> is not one of the values it accepts.` | Use a value from the [table](/formats/capture-ini/#settings) |
| `[Capture] Frames=<number> is negative.` | Use `0` or more |
| `The map <file> was not found.` | Check the path, and add the extension |
| `The map <file> could not be loaded.` | The file isn't a map that the game can play. The preceding line in the debug log may explain why |
| `Shroud=Player needs a playing seat: ...` | Add `Seats=Listed` and a player in `[Settings]` who isn't an observer |
| `The listed seats cannot be played: ...` | Correct the players. The text after it can mention `SPAWN.INI`, but means the sections in this file |
| `The map's LocalSize <numbers> leaves nothing to draw.` | The area is too small. Correct [`LocalSize`](/keys/localsize/) in the map, or use `Area=Full` |
| `No <width>x<height> drawing surface could be allocated.` | There isn't enough memory. For very large maps, use the 64-bit version |
| `<file> could not be written.` | Create the folder, or check whether it is write-protected |
| `Use either -CAPTURE=<file> or -CAPTUREMAP=<map> with -CAPTUREOUT=<png>, not both.` | Remove one of them from the command line |
| `A map capture needs both -CAPTUREMAP=<map> and -CAPTUREOUT=<png>.` | Add the missing option. The same error appears if there is only a `-CAPTURE=` without a file |

After a crash, there is normally also a [crash report](/using/crash-reports/).
