---
format_id: spawn-ini
title: Client launch file
summary: Contains the settings with which a client starts a skirmish, multiplayer match, mission, saved game or replay.
kind: file
source_files:
- code/launch/launchini.cpp
- code/launch/launchini.h
- code/launch/launcher.cpp
- code/launch/launcher_apply.cpp
- code/launch/launcher_replay.cpp
filenames:
- SPAWN.INI
related:
- type: format
  id: ini-syntax
- type: command
  id: launch:spawn
---

A client writes `spawn.ini` and starts the game with [`-SPAWN`](/using/command-line/#spawn). The game then skips the menu. Depending on the file, it starts a skirmish, a multiplayer match, a campaign mission, a saved game or a replay. When it is over, the program ends.

New clients can use a [launch request](/formats/launch-request/) instead, which can also return a result file. Use `spawn.ini` if the client already writes it, or if a file that can be read and edited as text is more important.

## Steps

1. Write the map, normally as `spawnmap.ini`, and then `spawn.ini`. Both have to be complete before the game starts.
2. Start the game with `-SPAWN`, and let its window come to the front. The game only continues to load when its window has the focus. If the client keeps the focus, the game waits without a message.
3. Don't change or delete the two files while the game is running. In a multiplayer match, the game copies `spawn.ini` when it saves for the first time, and a random map is read again at a restart.
4. Wait until the process ends. If the file has `WriteStatistics=yes`, read [`stats.dmp`](/formats/stats-dmp/) after a multiplayer match.

The game never changes or deletes `spawn.ini` or the map.

Write `spawn.ini` and the map into the game's own folder, which is the one with the program file. If the client starts the game with [`-USERDIR`](/using/command-line/#user-directory), write them into that folder instead. The game looks for a file name without a folder in these places, and uses the first file that it finds:

1. the folder set with `-USERDIR`
2. the game's own folder
3. the folder set with [`-DATADIR`](/using/command-line/#data-directory)
4. the [search folders](/formats/opents-ini/#folders) from `opents.ini`
5. the `ui` folder

So an old `spawn.ini` in the `-USERDIR` folder is used instead of a new one in the game's own folder. The game looks for `Scenario` and `CustomLoadScreen` in the same way, and after that in the MIX files. If their value contains a folder, the `-USERDIR` folder is skipped.

## Skirmish example

This is a complete file for a skirmish against one hard AI player. The map is in `spawnmap.ini`:

```ini title="spawn.ini"
[Settings]
Scenario=spawnmap.ini
Name=Boris
Side=1                  ; second country in [Houses]
Color=10                ; eleventh color in [Colors]
AIPlayers=1
AIDifficulty=2          ; hard
Credits=10000
TechLevel=10
UnitCount=5
GameSpeed=1             ; 0 is the fastest
Crates=yes
Firestorm=yes
AutoSaveGame=10800      ; in frames

[HouseCountries]
Multi2=0                ; the AI player

[HouseColors]
Multi2=1

[SpawnLocations]
Multi1=0                ; Boris starts at waypoint 0
Multi2=1                ; the AI player at waypoint 1
```

There are more examples for a [match](#multiplayer-matches), a [mission](#campaign-missions) and a [saved game](#resuming-a-saved-game).

## Values

`spawn.ini` follows the general [INI syntax](/formats/ini-syntax/):

- The text is UTF-8, with or without a byte order mark. A line that isn't valid UTF-8 is read as Windows-1252.
- The names of sections and keys are case-sensitive. The game ignores names that it doesn't know, so `credits=5000` has no effect.
- Everything after a `;` is a comment, even in a player's name. Remove semicolons from names.
- Spaces around names and values are removed.
- A key without a value and a section without keys are treated as missing.
- If a key appears twice in a section, the last value is used. If a section appears twice, its keys are combined.
- For yes and no, only the first character matters, in upper or lower case: `Y`, `T` or `1` is yes, and `N`, `F` or `0` is no. With any other value, such as `on`, the default is used.
- Numbers are whole numbers from `-2147483648` to `2147483647`. `$FF` and `FFh` are hexadecimal. Text gives `0`, not the default, unless it ends in `h`, and `12abc` gives `12`.

A wrong value has one of three results:

| Value | Result |
| --- | --- |
| Outside the limits of `ConnTimeout` or `ReconnectTimeout` | The nearest limit is used |
| Wrong in `[SpawnLocations]`, `NextSPAutoSaveId`, `NextSkirmishAutoSaveId`, `CustomLoadScreenPos` or a yes/no setting | The default is used, without a message |
| Outside the limits of any other setting that has limits on this page | The game shows an [error](#errors) and ends |

A setting is only checked in the types of games that use it.

## Game type

These keys in `[Settings]` determine what the game starts:

| Key | Type | Default | What it does |
| --- | --- | --- | --- |
| `LoadSaveGame` | yes/no | `no` | Loads a [saved game](#resuming-a-saved-game) |
| `SaveGameName` | file name | none | The saved game, needed with `LoadSaveGame=yes` |
| `IsSinglePlayer` | yes/no | `no` | Starts a [campaign mission](#campaign-missions) |
| `Scenario` | file name, up to 259 bytes | `spawnmap.ini` | The map or mission. Not used for saved games and replays |
| `ReplayFile` | file name or path | none | Plays this [replay](#replays) |

The first line that applies decides the type:

| Condition | Type |
| --- | --- |
| `ReplayFile` is set | Replay. All other settings are ignored |
| `LoadSaveGame=yes` | Saved game. The save contains what kind of game it is |
| `IsSinglePlayer=yes` | Campaign mission |
| More than one human player, observers included | Multiplayer match |
| Everything else | Skirmish |

One human player against AI players is always a skirmish. One player with one observer is a multiplayer match.

The game keeps a copy of a normal map for restarts. `Scenario` can also be a [map seed file](/formats/map-seed/) with the extension `.SED`, which the game reads again at each restart.

## Players

Every human player has a section: `[Settings]` for the one at this computer, and `[Other1]` to `[Other7]` for the others. The section alone adds the player, even if it only contains one key. A match has at most eight players, including AI players and observers.

| Key | Type | Default | What to enter |
| --- | --- | --- | --- |
| `Name` | text | none | Name of the player. Everything after 63 bytes is cut off, but never within a character |
| `Side` | number | `-1` | Country, or `-1` for a random one |
| `Color` | number | `-1` | Color, or `-1` for a random one |
| `Port` | number | see [Direct connections](#direct-connections) and [Tunnels](#tunnels) | UDP port or tunnel number, only for multiplayer |
| `Ip` | IPv4 address | `0.0.0.0` | Only in `[Other1]` to `[Other7]`, for [direct connections](#direct-connections) |

- **`Name`:** In a multiplayer match, every human player needs a different name. Upper and lower case don't make a difference here. In a skirmish, a missing name becomes `Player`. Missions don't use the name.
- **`Side`:** The position of the [country](/systems/countries/) in the `[Houses]` list, counted from `0`. Only the list in `rules.ini` counts, or in the file set as [`Rules`](/formats/opents-ini/#the-files-it-reads) in `opents.ini`. Countries that only the Firestorm rules or the map add can't be used. Don't use a country with [`MultiplayPassive=yes`](/keys/multiplaypassive/): its player gets no starting position and no units, and there is no error. A country with `Multiplay=no` works.
- **`Color`:** The position in the `[Colors]` list of the same file, counted from `0`. If a name is in the list twice, only the first one counts. The eight colors of the game's own menus are at the positions `1`, `10`, `23`, `36`, `13`, `27`, `19` and `16`. Two human players can't have the same color. An AI player can have the color of another player.

The game chooses random countries and colors in the same way as for [launch requests](/formats/launch-request/#random-countries-and-colors). They depend on `Seed`, so they are the same on all computers of a match.

### Player order

Several sections have the keys `Multi1` to `Multi8`, one for each player. **They are counted in two different ways:**

| Order | How to count | Sections |
| --- | --- | --- |
| File order | `[Settings]` is `Multi1`, `[Other1]` is `Multi2`, and so on up to `[Other7]`, which is `Multi8`. AI players get the numbers without a section, lowest first | `[HouseColors]`, `[HouseCountries]`, `[HouseHandicaps]` |
| Color order | First all human players, sorted by `Color` from the lowest to the highest, then the AI players in file order | `[SpawnLocations]`, `[IsSpectator]`, `[Multi1_Alliances]` to `[Multi8_Alliances]` |

Human players with `Color=-1` come first in color order. If there are several, they are sorted by `Name`, ignoring upper and lower case. Observers are sorted like all other human players.

The file order is different on every computer of a match, because everyone writes their own player into `[Settings]`. The color order is the same for all.

If the sections `[Other1]`, `[Other2]` and so on have no gaps, AI players have the same number in both orders. Never leave gaps in a multiplayer match, or the AI players can get different settings on each computer.

### AI players

`AIPlayers` and `AIDifficulty` are in `[Settings]`. The keys of the other three sections are `Multi1` to `Multi8`, in file order. They are ignored for human players and for numbers without a player.

| Section and key | Type | Default | What to enter |
| --- | --- | --- | --- |
| `[Settings]` `AIPlayers` | number | `0` | How many AI players, from `0` to 8 minus the number of human players |
| `[Settings]` `AIDifficulty` | number | `1` | `0` easy, `1` normal, `2` hard. For all AI players without a number in `[HouseHandicaps]` |
| `[HouseCountries]` `Multi1`–`Multi8` | number | `-1` | Country, like `Side` |
| `[HouseColors]` `Multi1`–`Multi8` | number | `-1` | Color, like `Color` |
| `[HouseHandicaps]` `Multi1`–`Multi8` | number | `-1` | `0` hard, `1` normal, `2` easy, `-1` for `AIDifficulty`. `3` to `6` are the same as `2` |
| `[Settings]` `DifficultyBasedAINames` | yes/no | `no` | `yes`: the AI players are called `Hard AI`, `Medium AI` or `Easy AI`, always in English. `no`: all are called `Computer`, in the language of the game |

The numbers in `[HouseHandicaps]` are in the opposite order to `AIDifficulty`: a hard AI is `0` there, but `AIDifficulty=2`.

With more than one human player, [`CompEasyBonus`](/keys/compeasybonus/) can make AI players one level harder. This only affects those that use `AIDifficulty`, and their names don't change.

### Starting positions

`[SpawnLocations]` contains `Multi1` to `Multi8`, in color order. Enter `0` to `7` for the waypoint with this number in the map. If the key is missing or its value is outside `0` to `7`, the game [chooses the position](/systems/starting-forces/#starting-positions).

It also chooses if the map doesn't have the waypoint. If two players have the same number, the first one in color order gets the position, and the game chooses another one for the second. There is no error in these cases. For observers, the key is ignored.

### Alliances

Each player can have a section for alliances, `[Multi1_Alliances]` to `[Multi8_Alliances]` in color order. Its keys are `HouseAllyOne`, `HouseAllyTwo`, `HouseAllyThree`, `HouseAllyFour`, `HouseAllyFive`, `HouseAllySix`, `HouseAllySeven` and `HouseAllyEight`. Each one contains the number of an ally, or `-1` for none, which is the default.

**These numbers are in color order too, but counted from `0`:** `HouseAllyOne=0` is an alliance with `Multi1`. It doesn't matter which of the eight keys contains which ally.

[Alliances](/systems/chat/#alliances) only work in one direction, so enter both. For `Multi1` and `Multi3`:

```ini title="spawn.ini"
[Multi1_Alliances]
HouseAllyOne=2          ; Multi3

[Multi3_Alliances]
HouseAllyOne=0          ; Multi1
```

They exist from the start, even with `AlliesAllowed=no`. The map can add more with [`Allies`](/keys/allies/), but not remove any.

A number without a player is an error. The game ignores repeated numbers, a player's own number, and all alliances with observers.

### Observers

`[IsSpectator]` contains `Multi1` to `Multi8`, in color order. With `yes`, this human player is an [observer](/systems/observers/). The default is `no`, and the key is ignored for AI players. Any number of human players can be observers, even all of them, and even in a skirmish.

An observer still has a color, which no other human player can have.

## Game options

These keys in `[Settings]` are for skirmish and multiplayer. Missions only use `GameSpeed` and `Seed`, and saved games only `GameSpeed`. The page about skirmish and multiplayer explains [what the options do](/systems/starting-forces/#game-options).

In multiplayer, all options have to be the same in the files of all players.

| Key | Type | Default | What it does |
| --- | --- | --- | --- |
| `Credits` | any number | `10000` | Credits at the start |
| `TechLevel` | any number | `10` | Highest tech level |
| `UnitCount` | any number | `0` | Number of starting units |
| `Bases` | yes/no | `yes` | Players start with an MCV |
| `AutoDeployMCV` | yes/no | `no` | The MCVs are deployed at the start |
| `MCVRedeploy` | yes/no | `yes` | Human players can turn construction yards back into MCVs |
| `ShortGame` | yes/no | `no` | Players are defeated when they have no buildings and no MCV |
| `GameSpeed` | `0` to `6` | `0` | [Game speed](/systems/game-options/#game-speed). `0` is the fastest |
| `Crates` | yes/no | `no` | Random crates |
| `MultiEngineer` | yes/no | `no` | Engineers only damage enemy buildings that are above red health, instead of capturing them |
| `BridgeDestroy` | yes/no | `yes` | `yes`: weapons can destroy bridges. `no`: they can't. `DestroyableBridges` in the map has no effect |
| `FogOfWar` | yes/no | `no` | Fog of war |
| `HarvesterTruce` | yes/no | `no` | Harvesters can't be damaged. No effect in a skirmish |
| `AlliesAllowed` | yes/no | `no` | Players can change alliances during the match. No effect on those in the file |
| `BuildOffAlly` | yes/no | `no` | Players can build [next to buildings of allies](/systems/base-adjacency/#building-next-to-allies) |
| `SharedControl` | yes/no | `no` | Players can let allies [control their units](/systems/chat/#shared-control). No effect in a skirmish |
| `CoachMode` | yes/no | `no` | Defeated players [don't see the whole map](/systems/observers/#coach-mode) |
| `AutoSurrender` | yes/no | `yes` | If a player leaves or loses the connection, `yes` destroys their units and buildings, and `no` gives them [to the AI](/systems/leaving-a-match/#takeover-by-the-ai). No effect in a skirmish |
| `AttackNeutralUnits` | yes/no | `no` | Units automatically attack neutral units and buildings that have a `Primary` weapon with a `Range` above `0` |
| `ScrapMetal` | yes/no | `no` | Destroyed vehicles, aircraft and buildings use [`ScrapExplosion`](/keys/scrapexplosion/) instead of `Explosion` if they have a `ScrapExplosion` |
| `PlayMoviesInMultiplayer` | yes/no | `no` | Plays the [movies of the map](/systems/starting-forces/#movies), even in a skirmish. All computers need the movie files |
| `Firestorm` | yes/no | `yes` | Uses the Firestorm rules |
| `Seed` | any number | `0` | Start value for everything random |

The defaults are fixed. `[MultiplayerDefaults]` in the rules and the player's own settings have no effect on them. Without `GameSpeed`, for example, the game runs at the highest speed.

Don't combine `Bases=no` and `ShortGame=yes`, unless the map gives every player a building or an MCV. Everyone else is defeated immediately.

`Seed` determines random starting positions, countries and colors. It also determines the terrain of a map with [`RandomMap=yes`](/keys/randommap/), but not the terrain of a `.SED` file, which contains its own seed. In a skirmish or mission, `0` means a new random number at each start. In multiplayer, `0` is a normal value, so write a new random number for each match.

## Multiplayer matches

Every computer needs its own file, with its own player in `[Settings]` and the others in `[Other1]`, `[Other2]` and so on. In this example, Boris and an AI player are allied against Alice. They are connected through a tunnel server:

```ini title="spawn.ini on Boris's computer"
[Settings]
Scenario=spawnmap.ini
Name=Boris
Side=1
Color=10                ; file order Multi1, color order Multi2
Port=12345              ; Boris's tunnel number
Host=yes
Seed=918273645          ; new for each match
AIPlayers=1
AIDifficulty=1
Credits=10000
GameSpeed=1
AutoSaveGame=7200

[Other1]
Name=Alice
Side=0
Color=1                 ; file order Multi2, color order Multi1
Port=-20001             ; Alice's tunnel number

[Tunnel]
Ip=203.0.113.7
Port=50000

[HouseCountries]
Multi3=0                ; the AI player, in file order

[HouseColors]
Multi3=23

[SpawnLocations]
Multi1=0                ; Alice, because the color order is used here
Multi2=1                ; Boris
Multi3=2                ; the AI player

[Multi2_Alliances]
HouseAllyOne=2          ; Boris with the AI player

[Multi3_Alliances]
HouseAllyOne=1          ; the AI player with Boris
```

In Alice's file, only the two players change places, and `Host` is missing:

```ini title="spawn.ini on Alice's computer"
[Settings]
Scenario=spawnmap.ini
Name=Alice
Side=0
Color=1
Port=-20001
Seed=918273645
AIPlayers=1
AIDifficulty=1
Credits=10000
GameSpeed=1
AutoSaveGame=7200

[Other1]
Name=Boris
Side=1
Color=10
Port=12345

; [Tunnel] and all sections after it are the same as in Boris's file
```

### Same settings

These have to be the same on all computers:

- the content of the map, and the rules and other game files
- all [game options](#game-options), `AIPlayers`, `AIDifficulty` and `AutoSaveGame`
- the human players with their `Name`, `Side` and `Color`
- `[HouseCountries]`, `[HouseColors]`, `[HouseHandicaps]`, `[SpawnLocations]`, `[IsSpectator]` and the sections for alliances
- `[Tunnel]`

These can be different:

- `Host`, and for direct connections `Ip` and `Port`
- `ConnTimeout` and `ReconnectTimeout`
- `QuickMatch`, `SkipScoreScreen`, `CustomLoadScreen` and `CustomLoadScreenPos`
- `WriteStatistics`, `GameID`, `MapHash`, `UIMapName` and `EnableReplayRecording`

`DifficultyBasedAINames` only changes names, but it is best to use the same value for all players.

The game doesn't compare the files. Before the first frame, it only compares the loaded matches, and ends with `Scenarios don't match.` if they are different. Differences in options that only matter later, such as `BuildOffAlly`, `AutoSurrender`, `SharedControl` or `AttackNeutralUnits`, aren't noticed then. The match goes out of sync later.

To find a difference, compare this line in the [logs](/using/debug-logging/) of all players:

```text
[Launch] Starting spawnmap.ini with session identity 1a2b3c4d.
```

The number at the end is the same if the files agree on the players, alliances, `Seed`, game options, `QuickMatch` and the names of the AI players. It doesn't include `Scenario`, `AutoSaveGame`, `[Tunnel]` and the settings that can be different, except `QuickMatch`. Saved games don't have this number.

### Tunnels

All packets go through the tunnel server if `[Tunnel]` has a `Port` other than `0`:

| Section and key | Type | Default | What to enter |
| --- | --- | --- | --- |
| `[Tunnel]` `Ip` | IPv4 address | `0.0.0.0` | Address of the tunnel server. For one on the same computer, `127.0.0.1` |
| `[Tunnel]` `Port` | `1` to `65535` | `0`, no tunnel | UDP port of the tunnel server |
| `[Settings]` `Port` | `-65535` to `65535`, not `0` | none | Tunnel number of this player |
| `[Other1]`–`[Other7]` `Port` | `-65535` to `65535`, not `0` | none | Tunnel number of the other player |

The tunnel number is the one that the server uses for the player. It isn't a UDP port: the game chooses a free port on this computer itself. Each player needs a different number, and it has to be the same in the files of all players. The game doesn't check this.

Only the lower 16 bits of a tunnel number are sent, so a negative number `n` is the same as `65536 + n`. Each packet begins with 4 bytes: the number of the sender and then the number of the receiver, 16 bits each, big-endian. The data of the game follows.

The `Ip` of the players is ignored with a tunnel.

### Direct connections

Without a tunnel, the computers send UDP packets directly to each other:

| Section and key | Type | Default | What to enter |
| --- | --- | --- | --- |
| `[Settings]` `Port` | `1` to `65535` | `1234` | UDP port that the game opens on this computer, on all network adapters |
| `[Other1]`–`[Other7]` `Ip` | IPv4 address | `0.0.0.0` | Address at which this computer can reach the other one |
| `[Other1]`–`[Other7]` `Port` | `1` to `65535` | none | UDP port at which this computer can reach the other one, normally the `Port` in the `[Settings]` of the other computer's file |

```ini title="spawn.ini on Boris's computer"
[Settings]
Port=1234               ; the rest as for any other match

[Other1]
Ip=192.0.2.15
Port=1234
```

Write addresses as four decimal numbers without leading zeros: `10.0.0.1`, not `010.0.0.1`. Names of servers and IPv6 addresses don't work, and neither does `0.0.0.0`. The same applies to the `Ip` in `[Tunnel]`.

### Timeouts

Both keys are in `[Settings]`. They are in ticks of 16 milliseconds, and the limits are `60` (0.96 seconds) and `36000` (9.6 minutes). `0` means `60`, not that the timeout is off.

| Key | Default | What it does |
| --- | --- | --- |
| `ConnTimeout` | `3600` (57.6 seconds) | How long this computer waits for the others to load the map after it has finished loading the map. The timer restarts whenever one of them makes progress. When it runs out, all players who haven't finished are removed |
| `ReconnectTimeout` | `2400` (38.4 seconds) | How long this computer waits for a player who doesn't answer, before the first frame and during the match |

If a player doesn't answer before the first frame, the game ends with `Other system not responding!`. During the match, the [reconnect window](/systems/reconnect-dialog/) appears. With a very low `ReconnectTimeout`, players are removed before the window opens.

Every computer uses its own values. The one with the shortest timeout removes a slow player first, so it is best to use the same values for all.

### The host

Set `Host=yes` in `[Settings]` of only one file. The default is `no`, and a match also works without a host.

The host can load saved games during the match and decides what happens when it goes [out of sync](/systems/reconnect-dialog/#out-of-sync-games). Without a host, or if the host leaves, the first remaining human player in color order does this, even an observer. In a match started with a [launch request](/formats/launch-request/), the order of `players` counts instead.

## Campaign missions

With `IsSinglePlayer=yes`, the game starts the mission in `Scenario`:

```ini title="spawn.ini"
[Settings]
IsSinglePlayer=yes
Scenario=GDI1A.MAP
CampaignID=0            ; GDI campaign in the original battle.ini
DifficultyModeHuman=2   ; hard
DifficultyModeComputer=0
GameSpeed=1
AutoSaveGame=10800

[GlobalFlags]
GlobalFlag5=yes         ; only if the mission needs it
```

| Section and key | Type | Default | What it does |
| --- | --- | --- | --- |
| `[Settings]` `CampaignID` | number | `-1` | The campaign that the mission belongs to, or `-1` for none |
| `[Settings]` `DifficultyModeHuman` | `0` to `2` | `1` | Difficulty of the player: `0` uses `[Easy]` in the rules, `1` `[Normal]`, and `2` `[Difficult]` |
| `[Settings]` `DifficultyModeComputer` | `0` to `2` | `1` | Difficulty of the AI, with the same three sections |
| `[Settings]` `DifficultyName` | text, first 31 bytes | none | Name of the difficulty in the message at the start of the mission. Without it, the message shows Hard, Medium or Easy for a `DifficultyModeComputer` of `0`, `1` or `2` |
| `[GlobalFlags]` `GlobalFlag0`–`GlobalFlag49` | yes/no | `no` | Sets this [global variable](/systems/campaign-progression/#global-variables) at the start of the mission. All others are cleared |

A mission also uses `GameSpeed`, `Seed`, `AutoSaveGame`, `NextSPAutoSaveId`, `CustomLoadScreen`, `CustomLoadScreenPos` and `QuickMatch`. All other settings are ignored. The mission determines the player's country and color and whether [Firestorm](/keys/requiredaddon-scenarios/) is used.

**Difficulty:** The [difficulty levels](/systems/difficulty/) of the menu are these pairs. A restart and the next missions use the same values.

| Menu | `DifficultyModeHuman` | `DifficultyModeComputer` |
| --- | --- | --- |
| Easy | `0` | `2` |
| Normal | `1` | `1` |
| Hard | `2` | `0` |

`DifficultyModeHuman` is used for all houses with [`PlayerControl=yes`](/keys/playercontrol/) in the map, and `DifficultyModeComputer` for all other houses. If the player's own house doesn't have `PlayerControl=yes`, it uses `DifficultyModeComputer` too.

**Campaigns:** `CampaignID` is counted from `0` in the order in which the game reads the [campaigns](/systems/campaign-progression/#new-campaigns): first all loose files with a name of the form `battle*.ini`, sorted by name, and then the files set as `Battle` and `BattleExpansion` in [`opents.ini`](/formats/opents-ini/#the-files-it-reads), which can also be in a MIX file. Within a file, the order of the list in `[Battles]` counts. If a campaign is in several lists, the first one determines its number.

The campaign only determines the introduction, the final movie and which side's loading screen is shown. It has no effect on which mission starts. If the [`CD`](/keys/cd/) of the campaign is below `2` or missing, the introduction plays before every mission that is started this way. To avoid that in a later mission, use `CampaignID=-1`.

**Later missions:** After a win, the campaign goes on with the missions that follow this one in [`mapsel.ini`](/formats/mapsel-ini/). If the map isn't in the list of the player's country there, those after the first mission follow. If there is no next mission, the game ends with `CampaignID=-1`. If only one mission should be played, its map needs `OneTimeOnly=yes` or `EndOfGame=yes`. Credits, timers and units from earlier missions can't be set.

The startup movies of the game are always skipped, but the movies and the briefing of the mission are shown.

## Resuming a saved game

To load a saved mission or skirmish, this is enough:

```ini title="spawn.ini"
[Settings]
LoadSaveGame=yes
SaveGameName=AUTOSAVE_SKIRMISH1.SAV
GameSpeed=1
AutoSaveGame=10800
```

Enter the file name with its extension. The game only looks in the folder [`Saved Games`](/formats/save-games/), which is in the `-USERDIR` folder or in the game's own folder. If the name contains another folder, that part is ignored.

Saved games from another version of the game can't be loaded, and neither can those from LAN matches that were set up in the menu.

The type of game, the map, the options, the players and the alliances all come from the save, even `CoachMode` and the names of AI players. These settings still come from the file:

- `GameSpeed` and `AutoSaveGame`. Always write them, or the game runs at the highest speed and without automatic saves.
- `SkipScoreScreen` and `QuickMatch`
- `CustomLoadScreen`, `CustomLoadScreenPos` and `DifficultyName`, which are only shown after a restart or at the start of the next mission
- for a multiplayer match, also the human players, `[IsSpectator]`, `[Tunnel]`, `Ip`, `Port`, `Host`, `ConnTimeout`, `ReconnectTimeout`, `WriteStatistics`, `GameID`, `MapHash` and `UIMapName`

If the player restarts a mission after loading it, the game normally reads the map file again. So write the same map under the same name before resuming, or set [`CarryScenarioFile=yes`](/formats/opents-ini/#saved-games) in `opents.ini` before the game is saved.

### Multiplayer saves

Every computer writes its own saves, `SVGM_000.NET` to `SVGM_999.NET`, with the same number for the same moment. To resume, every player has to load their own save with the same number:

```ini title="spawn.ini on Boris's computer"
[Settings]
LoadSaveGame=yes
SaveGameName=SVGM_003.NET
Name=Boris
Side=1
Color=10
Port=12345              ; tunnel numbers can be new
Host=yes
GameSpeed=1
AutoSaveGame=7200

[Other1]
Name=Alice
Side=0
Color=1
Port=-20001

[Tunnel]
Ip=203.0.113.7
Port=50000
```

With the first save of a match, the game copies `spawn.ini` to `spawnSG.ini` in the `Saved Games` folder. To resume the match, the client can use this copy as the new `spawn.ini`, add `LoadSaveGame` and `SaveGameName`, and update the addresses and tunnel numbers. If `spawn.ini` was changed during the match, the copy contains the changes.

- **Names:** The game finds the players in the save by `Name`, ignoring upper and lower case. All names have to be in the save, and `[Settings]` needs the name of the player who wrote it.
- **Colors:** `Side` and `Color` don't change anything in the match, but they have to be valid. `Color` still determines the order for `[IsSpectator]`, so use the values of the original file.
- **Observers:** Every observer in the save has to be an observer in the file, and nobody else can be one.
- **Missing players:** To resume without a player, remove their section. An AI takes over their units and buildings for good. If they came before an observer in color order, the numbers in `[IsSpectator]` change. One human player is enough to resume.
- **Later saves:** A save from the resumed match can't be loaded with the missing player anymore, and `spawnSG.ini` isn't written again. Remove the section from the copy too.
- **Game speed:** The match begins with the speed from the save. The first player in color order who isn't an observer then sets the `GameSpeed` of their file for everyone.

Before the match continues, the game compares the loaded games of all players, as at the start of a match.

:::caution

When a new multiplayer match starts, the game deletes `spawnSG.ini` and all the files from `SVGM_000.NET` to `SVGM_999.NET` from the previous match. If players should be able to resume older matches, copy these files to another folder first, and back before the match is resumed.

:::

## Automatic saves

These keys are in `[Settings]`:

| Key | Type | Default | What it does |
| --- | --- | --- | --- |
| `AutoSaveGame` | frames | `0` | Time between two automatic saves, in all types of games. `0` or a negative number turns them off |
| `NextSPAutoSaveId` | `1` to `5` | `1` | Number of the next automatic save in a mission, `AUTOSAVE1.SAV` to `AUTOSAVE5.SAV` |
| `NextSkirmishAutoSaveId` | `1` to `5` | `1` | Number of the next automatic save in a skirmish, `AUTOSAVE_SKIRMISH1.SAV` to `AUTOSAVE_SKIRMISH5.SAV` |

The player's own [`AutoSaveInterval`](/keys/autosaveinterval/) isn't used, even if `AutoSaveGame` is missing. In multiplayer, `AutoSaveGame` has to be the same for all players, or they don't have the same saves.

The game uses the five numbers in turn. It doesn't tell the client which number comes next, so the client has to find the newest file and enter the number after it. Without the two keys, every start begins with `1`, and short sessions always overwrite the same file. After a saved game is loaded, the game uses the numbers that are stored in it and ignores both keys.

The numbers of [multiplayer saves](/formats/save-games/#numbered-multiplayer-saves) can't be set. A new match begins with `SVGM_000.NET`.

## Display

These keys in `[Settings]` only change what this player sees:

| Key | Type | Default | What it does |
| --- | --- | --- | --- |
| `QuickMatch` | yes/no | `no` | Shows all players as `Player 1` to `Player 8`, in color order, instead of their names. The log and `stats.dmp` still contain the names |
| `SkipScoreScreen` | yes/no | `no` | No [score screen](/systems/leaving-a-match/#score-screen) after a skirmish or multiplayer match. Movies at the end still play. No effect in missions |
| `CustomLoadScreen` | file name, up to 259 bytes | none | Picture for the loading screen |
| `CustomLoadScreenPos` | `x,y` | none | Position of the loading text (missions and skirmish) or the progress bars (multiplayer) in this picture |

`DifficultyBasedAINames` is under [AI players](#ai-players), and `DifficultyName` under [Campaign missions](#campaign-missions).

```ini title="spawn.ini"
[Settings]
CustomLoadScreen=load42.pcx
CustomLoadScreenPos=550,236
```

The picture has to be a PCX file with 256 colors or 24-bit color. It is shown in the center of the screen and isn't scaled. If the file is missing, the game shows its own loading screen.

`CustomLoadScreenPos` is counted in pixels from the top left corner of the picture. Both numbers have to be above `0`. Otherwise, the bars are where they are on the game's own loading screen.

In a campaign, the picture is used for all following missions too.

Saved games keep the name of the picture and the position. After a saved game is loaded, the first restart shows the picture specified by `CustomLoadScreen` in the current file if that setting is present. Otherwise, it shows the picture from the save.

## Match statistics

These keys in `[Settings]` are for [`stats.dmp`](/formats/stats-dmp/), which the game writes when a multiplayer match ends or the player leaves it:

| Key | Type | Default | What it does |
| --- | --- | --- | --- |
| `WriteStatistics` | yes/no | `no` | Writes the file. Never in a skirmish or mission, and never on the computer of an observer |
| `GameID` | number | `0` | Number of the match. A negative number `n` is written as `4294967296 + n` |
| `MapHash` | text | none | Identifies the map. The game doesn't check it. Without it, the field is missing in the file |
| `UIMapName` | text | none | Name of the map. Without it, the game uses the name from the map |

[Replays](#replays) contain the `UIMapName` too.

## Replays

The game records every new skirmish and multiplayer match as a replay, for example as `Replays\2026-11-21 18-05-09 Tread Lightly.cncr`. The folder `Replays` is in the `-USERDIR` folder or in the game's own folder. The name of the file has the local time at the start, and the `UIMapName` or the name in the map. The game never deletes replays.

To record nothing, set this key in `[Settings]`:

| Key | Type | Default | What it does |
| --- | --- | --- | --- |
| `EnableReplayRecording` | yes/no | `yes` | Records the match |

Missions, loaded games, replays and matches with [`-TIME`](/using/command-line/#tournament-time) are never recorded. The [launch request](/formats/launch-request/#recording) has more settings for replays, and explains when they contain the map.

To play a replay, set `ReplayFile` in `[Settings]`. A relative path starts at the game's folder:

```ini title="spawn.ini"
[Settings]
ReplayFile=Replays\2026-11-21 18-05-09 Tread Lightly.cncr
```

This does the same as a [`replay` request](/formats/launch-request/#replay) with this `file`. The page about launch requests explains which replays work and where the game finds the map.

## Errors

If the game rejects a setting in `spawn.ini`, it shows a message with the first error and ends when the player confirms it. It never goes to the menu. The text is always in English, and the [log](/using/debug-logging/) contains it after `[Launch] The launch request was rejected: `.

The [exit code](/formats/launch-request/#exit-codes) is then `1`. It is also `1` if the map or the save couldn't be loaded, or if the match ended before the first frame because the players had loaded different games. After a match, it is `0`. A client that needs to know the reason can read the log, or use a [launch request](/formats/launch-request/) with a result file.

`-SPAWN` doesn't work together with [`-LAUNCH`](/using/command-line/#launch), [`-REPLAY`](/using/command-line/#replay), [`-VERIFYREPLAY`](/using/command-line/#verify-replay) or the options for [map pictures](/formats/picture-ini/). The game then exits without reading `spawn.ini`.

Most messages begin with the section and the key: `SPAWN.INI [Other1] Side: `. **Players are counted from `0` in color order.** In the tables, `N` stands for a number, and `X` for a name or address.

### Wrong settings

These messages appear for a skirmish or a multiplayer match. The ones about names, ports and addresses are only for multiplayer.

| Message | Section and key |
| --- | --- |
| `The game was started with -SPAWN, but there is no SPAWN.INI.` | None |
| `There is no human player.` | None. `[Settings]` and `[Other1]` to `[Other7]` are all missing |
| `AIPlayers is N, but it must be from 0 to N.` | `[Settings]`. The maximum depends on the number of human players |
| `MultiN is N, but it must be from -1 to 6.` | `[HouseHandicaps]` |
| `N isn't a player. Use 0 to 7, or -1 for none.` | The section for alliances. The number is below `-1` |
| `Player N is allied with player N, but there is no such player.` | The section for alliances. There is no player with this number |
| `The country of player N is N, but it must be from -1 to N.` | `Side` or `[HouseCountries]` |
| `The color of player N is N, but it must be from -1 to N.` | `Color` or `[HouseColors]` |
| `Players N and N are both human and have the same color, N.` | `Color` |
| `Player N has no name.` | `Name` |
| `Players N and N have the same name.` | `Name` |
| `The option GameSpeed is N, but it must be from 0 to 6.` | `[Settings] GameSpeed`, also in missions |
| `The option AIDifficulty is N, but it must be from 0 to 2.` | `[Settings] AIDifficulty` |
| `The tunnel address X isn't a valid IPv4 address.` | `[Tunnel] Ip` |
| `The tunnel port is N, but it must be from 1 to 65535.` | `[Tunnel] Port`. A negative number appears as a large positive one |
| `The network port is N. With a tunnel, it must be from -65535 to 65535 and not 0.` | `[Settings] Port` |
| `With a tunnel, the port of player N must be from -65535 to 65535 and not 0.` | `Port` in `[Other1]` to `[Other7]` |
| `The network port is N, but it must be from 1 to 65535.` | `[Settings] Port` |
| `The port of player N is N, but it must be from 1 to 65535.` | `Port` in `[Other1]` to `[Other7]` |
| `The address of player N is X, which isn't a valid IPv4 address.` | `Ip` in `[Other1]` to `[Other7]` |
| `The game couldn't open the network connection.` | None. Another program may be using the port |

In a mission, these three settings can be wrong too:

| Message | Section and key |
| --- | --- |
| `The option Campaign is N, but it must be from -1 to N.` | `[Settings] CampaignID` |
| `The option CampaignPlayerDifficulty is N, but it must be from 0 to 2.` | `[Settings] DifficultyModeHuman` |
| `The option CampaignComputerDifficulty is N, but it must be from 0 to 2.` | `[Settings] DifficultyModeComputer` |

### Saved games

For a saved mission or skirmish, only `SaveGameName` and `GameSpeed` are checked. For a multiplayer match, the game also checks the names, `Side`, `Color` and the network settings, with the same limits as for a new match. It ignores wrong values in all other settings.

| Message | Cause |
| --- | --- |
| `No saved game was given.` | `SaveGameName` is empty |
| `The game speed is N, but it must be from 0 to 6.` | `GameSpeed` |
| `The saved game X is missing or can't be read.` | The file isn't in the `Saved Games` folder, or it is damaged |
| `The saved game X is from a different version of the game.` | Another version of OpenTS wrote it |
| `The saved game X is from a LAN game that was started in the menu. A launcher can't load it.` | The match wasn't started by a client |
| `A saved multiplayer game needs players and network settings.` | `[Settings]` and `[Other1]` to `[Other7]` contain no player |
| `The name of player N must have 1 to 63 bytes.` | `Name` is missing |
| `Players N and N have the same name.` | Two players have the same `Name` |
| `The country of player N is N, but it must be from -1 to N.` | `Side` |
| `The color of player N is N, but it must be from -1 to N.` | `Color` |
| `The saved game X couldn't be loaded.` | The game couldn't load the content, for example because it needs Firestorm |
| `The human players aren't the same as in the saved game X.` | A player isn't in the save, an observer was a player or the other way round, or another player wrote the save |

The messages about ports, addresses and the network connection are the same as for a new match.

### While loading

| What happens | Cause |
| --- | --- |
| `Unable to read scenario!` | The map is missing, or the mission needs Firestorm and it isn't installed. If the map is missing, the log contains `Load_Scenario_File - X is not available` |
| `Unable to read scenario X: its map data is damaged.` | The map is damaged |
| `Scenarios don't match.` | The files, maps or rules of the players are [different](#same-settings) |
| `Other system not responding!` | A computer didn't answer before the first frame. Its address, port or tunnel number is wrong, a firewall blocks it, or its game has ended |
| The game waits without a message | Its window doesn't have the focus |
| The game ends without a message | It is already running. A second copy needs [`-MULTIINSTANCE`](/using/command-line/#multiple-instances) |
| The menu appears | `-SPAWN` is missing on the command line |

### Log

Some lines in the log show how the game has understood the file:

| Line | Meaning |
| --- | --- |
| `[Launch] Read SPAWN.INI.` | The file was found and read |
| `[Launch] Starting X with session identity N.` | A new game starts |
| `[Launch] Loaded the saved game X.` | The saved game was loaded |
| `[Players] Player 0, human Alice: country 0 GDI (given), color 1 (drawn)` | One line for each player in color order. `drawn` means that the game chose the value |
| `Seed is 0000002a` | The seed that is used, as a hexadecimal number |
| `[Launch] Seat 3 has difficulty 5. The game uses 2 instead.` | A number from `3` to `6` in `[HouseHandicaps]`. The players are counted from `1` in color order |
| `Loading screen X (from the launch file)` | `CustomLoadScreen` is used |
| `The load screen X is missing.` | The file for `CustomLoadScreen` wasn't found |
| `Wrote spawnSG.ini next to the multiplayer saves` | The copy for resuming the match was written |
| `Couldn't read SPAWN.INI for spawnSG.ini` | The file was deleted during the match. The game tries again at the next save |

## Unused settings

Some clients write settings for other versions of the game. OpenTS ignores these:

| Key | What to know |
| --- | --- |
| `Protocol`, `FrameSendRate`, `MaxAhead`, `PreCalcMaxAhead` | The game sets the network timing itself |
| `Ip` in `[Settings]` | Only the addresses of the other players are used |
| `ContinueWithoutHumans` | A match normally ends when no human player is left. A match with only [observers](/systems/observers/) and AI players continues |
| `ReadMissionSection`, `CustomMissionID` | For the loading screen of a custom mission, use `CustomLoadScreen` |
| `AimableSams` | Has no effect |
| `Tournament` | Has no effect |
