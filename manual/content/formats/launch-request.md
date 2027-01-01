---
format_id: launch-request
title: Launch request
summary: A file with which a launcher starts a game, loads a saved game, plays a replay or makes a picture of a map, and the result file that the game writes back.
kind: file
source_files:
- code/launch/launcher.cpp
- code/launch/launcher_apply.cpp
- code/launch/launcher_replay.cpp
- code/replay/replayrecorder.cpp
- code/replay/replayrecorder_game.cpp
- code/replay/replayplayback.cpp
- code/replay/replayplayback_game.cpp
- code/queue.cpp
- code/launch/gamelaunch.cpp
- code/gamedirs.cpp
- code/except.cpp
- code/launch/launchmessages.cpp
- code/launch/launchstatistics.cpp
- code/mpscore.cpp
filenames:
- '*'
related:
- type: command
  id: launch:launch
- type: format
  id: spawn-ini
- type: format
  id: picture-ini
- type: format
  id: stats-dmp
---

A launcher or client writes this file and starts the game with [`-LAUNCH=<file>`](/using/command-line/#launch). The game then skips its startup movies and menus, does what the file asks for, and exits. It can start a mission, a skirmish or a multiplayer match, load a saved game, [play](/formats/launch-request/#replay) or [verify](/formats/launch-request/#verify) a replay, or [draw a map](/formats/picture-ini/) as a PNG picture. If the launcher asks for one, the game also writes a result file.

The older [`spawn.ini`](/formats/spawn-ini/) starts the same types of games and is easier to write, because it is a text file. Use a launch request in new launchers: its file can have any name, and the game can write a result file for it.

The request and the result are messages in the binary encoding of [Protocol Buffers](https://protobuf.dev/) (proto3), `cnclaunch.Request` and `cnclaunch.Result`. The schema is [`docs/launch/launch.proto`](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/launch/launch.proto) in the OpenTS repository. With `protoc`, it can be turned into code for most programming languages. The schema also has fields that the game doesn't use yet. If one of its comments contradicts this page, this page is right for the current version.

## Steps

1. Create a `Request` with `version` set to `1` and one of `play`, `load`, `picture`, `replay` or `verify`.
2. Set `result_path`, and a new `request_id` for each start. The result repeats the `request_id`, so the launcher can recognize an old file.
3. Write the request to a file, with any name and in any folder. Delete an old file at `result_path`.
4. Start `Game.exe` with `-LAUNCH=` and the full path of the request. If the path has spaces, put the whole option in quotes: `"-LAUNCH=C:\My Launcher\request.bin"`. The option can have up to 511 bytes, including `-LAUNCH=`.
5. Wait until the process has ended. This can take as long as the player plays.
6. Read the result file. `code` says whether the request worked. If there is no file, see [No result file](/formats/launch-request/#no-result-file).

Always check the result file and not only the [exit code](/formats/launch-request/#exit-codes) of the process, because that is also `0` if another copy of the game was running.

The game reads the request only once, right after it was started. The launcher can delete it when the process has ended.

Only one copy of the game can run at a time, unless it was started with [`-MULTIINSTANCE`](/using/command-line/#multiple-instances). A second copy exits immediately and writes no result file. This doesn't apply to `picture` and `verify`, which also work while another copy is running.

## Examples

### Skirmish

This is a skirmish against one easy AI, in the text format of Protocol Buffers:

```text title="request.txt"
version: 1
request_id: "skirmish-1"
result_path: "result.bin"
play {
  map_path: "mymap.map"
  game {
    kind: GAME_KIND_SKIRMISH
    players { name: "Anna" human: true country: -1 color: -1 start: -1 }
    players { country: -1 color: -1 start: -1 ai_level: 2 }
    options { key: "Credits" number: 5000 }
    options { key: "ShortGame" flag: true }
    options { key: "GameSpeed" number: 2 }
  }
  session { local_player: 0 }
}
```

The game can't read the text itself. This command turns it into a request:

```text title="Command Prompt"
protoc --encode=cnclaunch.Request launch.proto < request.txt > request.bin
Game.exe -LAUNCH=request.bin
```

Use the Command Prompt or a batch file for `protoc`. PowerShell doesn't know `<`, and some versions damage the binary output.

`-1` leaves the country, color and starting position to the game. `local_player: 0` has to be there even though it is `0`, because this field is required.

### Result

`protoc` can also turn a result file into text:

```text title="Command Prompt"
protoc --decode=cnclaunch.Result launch.proto < result.bin
```

After Anna has won, it contains this:

```text
request_id: "skirmish-1"
code: RESULT_CODE_OK
scenarios {
  map_path: "MYMAP.MAP"
  outcome: GAME_OUTCOME_WON
  completed: true
  last_frame: 25311
  replay_path: "C:\\Games\\OpenTS\\Replays\\2026-11-21 18-05-09 Tread Lightly.cncr"
  house: 0
  elapsed_micros: 921450000
  statistics {
    ...
  }
}
```

### Multiplayer match

This is the request for the first of two computers. The addresses are for a local network:

```text title="request.txt"
version: 1
request_id: "match-1"
result_path: "result.bin"
play {
  map_path: "mymap.map"
  game {
    kind: GAME_KIND_MULTIPLAYER
    seed: 918273645
    players { name: "Anna" human: true country: 0 color: 1 start: -1 }
    players { name: "Ben" human: true country: 1 color: 10 start: -1 }
    options { key: "GameSpeed" number: 2 }
  }
  session { local_player: 0 host: true }
  network {
    port: 1234
    peers { player: 1 address: "192.168.0.12" port: 1234 }
  }
}
```

The second computer gets the same `game`, but its own `session` and `network`:

```text
  session { local_player: 1 }
  network {
    port: 1234
    peers { player: 0 address: "192.168.0.11" port: 1234 }
  }
```

### Saved game

```text title="request.txt"
version: 1
request_id: "load-1"
result_path: "result.bin"
load {
  save: "AUTOSAVE1.SAV"
  game_speed: 2
}
```

## File paths

All paths are UTF-8, and `/` and `\` both work. "Relative" means that the path has no drive and doesn't begin with `/` or `\`. The game's folder is the one with `Game.exe`, regardless of the folder in which the launcher started it. The user folder is the one from [`-USERDIR`](/using/command-line/#user-directory). Without that option, it is the game's folder.

| Path | Where the game looks for the file |
| --- | --- |
| The request in `-LAUNCH=`, `replay.file` and `verify.file` | A relative path starts at the game's folder |
| `result_path`, `picture.out_path`, `recording.file_out` and `verify.out_path` | A relative path starts at the user folder |
| `map_path` and `load_screen.image`, only a file name | In the user folder first, then in the game's folder and [all other places](/formats/opents-ini/#the-order-files-are-searched-for-in), including the MIX files |
| `map_path` and `load_screen.image`, relative with a folder, such as `Maps\mymap.map` | From the game's folder first, then from the data folder and the folders in `SearchPaths`, but not from the user folder |
| `load.save` | Only a file name, in the folder `Saved Games` of the user folder |

A full path is always used as it is. Use one for `map_path` if another file with the same name could be in one of the other folders.

Always give the name of the map with its extension, because the game doesn't add one. A [map seed file](/formats/map-seed/) (`.SED`) has to be in `Saved Games`, except `RandMap.Sed`.

## Request

In these tables, "Required" means that the game rejects the request without the field. A `bool` that is missing is `false`.

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `version` | `uint32` | Required | Always `1` |
| `play` | [`Play`](/formats/launch-request/#play) | | Starts a new game |
| `load` | [`Load`](/formats/launch-request/#load) | | Loads a saved game |
| `picture` | [`Picture`](/formats/launch-request/#picture) | | Makes a picture of a map |
| `replay` | [`Replay`](/formats/launch-request/#replay) | | Plays a replay |
| `verify` | [`Verify`](/formats/launch-request/#verify) | | Checks that a replay plays out as it was recorded |
| `result_path` | `string` | No result file | Path of the [result file](/formats/launch-request/#result-file) |
| `request_id` | `string` | Empty in the result | Any text. The game copies it to the result |
| `channel` | `string` | | Not used by the game |

One of `play`, `load`, `picture`, `replay` and `verify` is required, and only one can be set.

### Play

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `game` | [`Game`](/formats/launch-request/#game) | Required | Type of game, players and options |
| `map_path` | `string` | Required | The map or mission, up to 259 bytes. See [File paths](/formats/launch-request/#file-paths) |
| `session` | [`Session`](/formats/launch-request/#session) | Required | Settings of this computer |
| `network` | [`Network`](/formats/launch-request/#network) | Required in multiplayer | Connection to the other players. Rejected in a mission or skirmish |
| `recording` | [`Recording`](/formats/launch-request/#recording) | Skirmish and multiplayer are recorded | Settings of the replay file |
| `fixture` | `Fixture` | | Always rejected in this version, even if it is empty |

**In multiplayer, send the same `game` to all computers.** The game doesn't compare the requests. It compares the loaded games before the first frame and ends if it finds a difference. A difference that it doesn't find there can let the match go out of sync later. The map also has to be the same file for everyone, but `map_path` can differ. In `session`, only `autosave_interval` has to be the same.

The game doesn't check before the start whether the map exists and works. If it can't load the map, it shows a message, and after the player has closed it, the result has the code `3`.

A new multiplayer match deletes the multiplayer saves of the match before it from [`Saved Games`](/formats/save-games/). If players should be able to continue the older match, the launcher has to copy the files first.

### Game

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `kind` | `GameKind` | Required | `1`: campaign mission, `2`: skirmish, `3`: multiplayer |
| `seed` | `optional fixed32` | Required in multiplayer, otherwise random | Start value for all random numbers. `0` is a value like any other |
| `players` | list of [`Player`](/formats/launch-request/#players) | Required | Up to 8 players, first all humans, then all AI players |
| `options` | list of [`Option`](/formats/launch-request/#options) | All defaults | Game options |
| `anonymous` | `bool` | `false` | Shows "Player 1", "Player 2" and so on in place of the names |
| `global_flags` | list of `uint32` | All off | Numbers of the [global variables](/systems/campaign-progression/#carry-over) that are on when the mission starts, from `0` to `49`, in ascending order, each only once. Only for missions, otherwise rejected |

The number of players has to fit the `kind`:

| `kind` | Players |
| --- | --- |
| `1` | One human |
| `2` | One human, and any number of AI players |
| `3` | At least two humans, and any number of AI players |

Observers count as humans. There is no option for the number of AI players, because it is the number of entries without `human: true`.

In a skirmish or multiplayer match, the position of a player in the list, counted from `0`, is also the number of the player's house.

### Players

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `name` | `string` | Required for humans. An AI gets the usual name | Up to 63 bytes. In multiplayer, two humans can't have the same name, and upper and lower case of A to Z are the same |
| `human` | `bool` | `false`, an AI | `true` for a human |
| `observer` | `bool` | `false` | `true` for a human who only [watches](/systems/observers/). Rejected for an AI, and has no effect in a mission |
| `country` | `sint32` | `0`, the first country | Position in the list of [countries](/systems/countries/#new-countries), counted from `0`, or `-1` for a random one |
| `color` | `sint32` | `0`, the first color | Position in [`[Colors]`](/formats/rules-registries/#colors), counted from `0`, or `-1` for a random one. Two humans can't have the same one, but an AI can have the color of somebody else |
| `start` | `sint32` | `0`, the first position | Starting position from `0` to `7`, or `-1` to let the game choose |
| `ai_level` | `optional sint32` | The option `AIDifficulty` applies | `0` is a hard AI, `1` a normal one and `2` an easy one. Rejected for a human |
| `allies` | list of `uint32` | No allies | Positions of the players that this player is allied with, in ascending order, each only once, without observers and the player itself |

`country`, `color` and `start` are not random if they are missing. Set all three to `-1` for a random player.

The game rejects values that are out of range. In a mission, it neither checks nor uses `country`, `color` and `start`, because the map determines the house of the player.

An alliance only works in one direction. For a normal [alliance](/systems/chat/#starting-alliances), both players need the position of the other one in `allies`. The list of an observer has no effect. A map can add more alliances.

If the map doesn't have the position in `start`, or a player further up in the list has already chosen it, the game chooses [another one](/systems/starting-forces/#starting-positions). It doesn't reject a match with more players than the map has positions for, so the launcher has to check this. Without enough open ground, the game can stop reacting. A country with [`MultiplayPassive=yes`](/keys/multiplaypassive/) gets no starting position and no units, so don't offer these countries to players. A country without [`Multiplay=yes`](/keys/multiplay/) works.

The game doesn't use `house` (`uint32`), `country_name` (`string`), `resolved_country`, `resolved_color` and `resolved_start` (`optional sint32`).

### Random countries and colors

For a `country` of `-1`, the game chooses one of the countries with [`Multiplay=yes`](/keys/multiplay/). If there are none, it uses the first country.

For a `color` of `-1`, it chooses one of the eight colors from the menu that no other player has. The game uses whichever of entries `1`, `10`, `13`, `16`, `19`, `23`, `27` and `36` exist in `[Colors]`, counting from `0`. If all of them are taken, it chooses another free entry, and if there is none, any entry.

The game first chooses for the humans and then for the AI players, both in the order of the list. The result depends on `seed`, so it is the same on all computers. The debug log has a line that begins with `[Players] Player` for each player, with the country and color.

### Options

| Field | Type | Contents |
| --- | --- | --- |
| `key` | `string` | Name of the option, case-sensitive |
| `number` | `sint64` | Value of an option of the type "Number" |
| `flag` | `bool` | Value of an option of the type "Flag" |
| `text` | `string` | Always rejected, because no option has this type |

Each option needs either a `number` or a `flag`, and can only be there once. The game rejects unknown options, options that don't belong to this type of game, values of the wrong type and numbers outside the range.

The game accepts these options in all types of games:

| Key | Type | Default | Effect |
| --- | --- | --- | --- |
| `Firestorm` | Flag | `true` | Starts a skirmish or multiplayer match with Firestorm. In a mission it has no effect, because [`RequiredAddOn`](/keys/requiredaddon-scenarios/) in the map determines this |
| `GameSpeed` | Number, `0` to `6` | `0`, the fastest | [Game speed](/systems/game-options/#game-speed), higher is slower. The player's own setting isn't used |

These are only for missions:

| Key | Type | Default | Effect |
| --- | --- | --- | --- |
| `Campaign` | Number, `-1` to the last campaign | `-1`, none | Position of the campaign in the [list of campaigns](/systems/campaign-progression/#new-campaigns), counted from `0`. It determines the first movie and the final movie, but not the map |
| `CampaignPlayerDifficulty` | Number, `0` to `2` | `1` | [Difficulty](/systems/difficulty/) of the player: `0` easy, `1` normal, `2` hard |
| `CampaignComputerDifficulty` | Number, `0` to `2` | `1` | Difficulty of the AI, the other way round: `0` is a hard AI, `2` an easy one |

For the levels from the menu, set `CampaignPlayerDifficulty` to `0` and `CampaignComputerDifficulty` to `2` for Easy, or to `2` and `0` for Hard. The player's difficulty applies to houses with [`PlayerControl=yes`](/keys/playercontrol/) in the map, and the AI's difficulty to all others. The setting that the player has chosen in the menu isn't used.

After the player wins a mission, the campaign continues [as usual](/systems/campaign-progression/#mission-order), even with a `Campaign` of `-1`. The game exits after the last mission, or when the player quits. To start a single mission, set [`OneTimeOnly=yes`](/keys/onetimeonly/) in its map, so that no other one follows.

These are only for skirmish and multiplayer. Most of them are also [game options](/systems/starting-forces/#game-options) in the menus:

| Key | Type | Default | Effect |
| --- | --- | --- | --- |
| `AIDifficulty` | Number, `0` to `2` | `1` | Difficulty of all AI players without an `ai_level`, the other way round: `0` is an easy AI, `2` a hard one |
| `AlliesAllowed` | Flag | `false` | Players can change [alliances](/systems/chat/#alliances) during the match |
| `AttackNeutralUnits` | Flag | `false` | Units automatically attack armed [neutral units and buildings](/systems/target-selection/#choosing-a-target) |
| `AutoDeployMCV` | Flag | `false` | The first MCV of each player is deployed at the start, if there is enough room |
| `Bases` | Flag | `true` | Players start with an [MCV](/systems/starting-forces/#starting-units) |
| `BridgeDestruction` | Flag | `true` | Bridges can be destroyed |
| `BuildOffAlly` | Flag | `false` | Players can build [next to their allies](/systems/base-adjacency/#building-next-to-allies) |
| `CoachMode` | Flag | `false` | Defeated players don't see the whole map, but can still write to their allies. See [Coach mode](/systems/observers/#coach-mode) |
| `Crates` | Flag | `false` | [Crates](/systems/crates/#random-crates) appear on the map |
| `Credits` | Number, signed 32 bits | `10000` | Credits at the start |
| `FogOfWar` | Flag | `false` | [Fog of war](/systems/map-visibility/#fog-of-war) |
| `HarvesterTruce` | Flag | `false` | Harvesters [can't be damaged or stolen](/systems/harvesting/#harvester-truce). Has no effect in a skirmish |
| `MCVRedeploy` | Flag | `true` | Players can turn a Construction Yard [back into an MCV](/systems/deploying/#undeploying) |
| `MultiEngineer` | Flag | `false` | It normally takes [several engineers](/systems/capture/#multi-engineer) to capture an undamaged building |
| `PlayMovies` | Flag | `false` | Plays the [movies of the map](/systems/starting-forces/#movies) |
| `ScrapMetal` | Flag | `false` | Destroyed units use [`ScrapExplosion`](/keys/scrapexplosion/) |
| `SharedControl` | Flag | `false` | Players can [share the control](/systems/chat/#shared-control) of their units with allies. Has no effect in a skirmish |
| `ShortGame` | Flag | `false` | Players who have lost all buildings and MCVs are normally [defeated](/systems/leaving-a-match/#defeat) |
| `SurrenderOnDisconnect` | Flag | `true` | Destroys the base of a player who leaves. With `false`, the AI [takes it over](/systems/leaving-a-match/#takeover-by-the-ai) |
| `TechLevel` | Number, signed 32 bits | `10` | Highest [tech level](/keys/techlevel/) that players can build |
| `UnitCount` | Number, signed 32 bits | `0` | Determines how many [random units](/systems/starting-forces/#starting-units) each player starts with. `0` gives none. With `Bases`, `1` normally gives none either, because the MCV counts too |

With several humans, AI players with the level from `AIDifficulty` can be [one level harder](/systems/difficulty/#skirmish-and-multiplayer). Those with an `ai_level` always have this level.

Six options have another name in [`spawn.ini`](/formats/spawn-ini/):

| Launch request | `spawn.ini` |
| --- | --- |
| `BridgeDestruction` | `BridgeDestroy` |
| `Campaign` | `CampaignID` |
| `CampaignComputerDifficulty` | `DifficultyModeComputer` |
| `CampaignPlayerDifficulty` | `DifficultyModeHuman` |
| `PlayMovies` | `PlayMoviesInMultiplayer` |
| `SurrenderOnDisconnect` | `AutoSurrender` |

### Session

These settings are for the computer that gets this request. The column "Games" says where a field has an effect:

| Field | Type | Games | If it is missing | Contents |
| --- | --- | --- | --- | --- |
| `local_player` | `optional uint32` | All | Required for `play`, and to load a multiplayer save | Position of this computer's player in the list of players. In a mission always `0`. It has to be a human and can be an observer |
| `host` | `bool` | Multiplayer | `false` | Makes this player the [host](/formats/spawn-ini/#the-host). Set it for one player only, preferably the first human in the list |
| `autosave_interval` | `uint32` | All | `0`, no autosaves | Frames between two automatic saves. In multiplayer, it has to be the same on all computers |
| `next_campaign_autosave` | `uint32` | New mission | `0` | Next file for an autosave: `0` is `AUTOSAVE1.SAV`, `4` is `AUTOSAVE5.SAV` |
| `next_skirmish_autosave` | `uint32` | New skirmish | `0` | The same for `AUTOSAVE_SKIRMISH1.SAV` to `AUTOSAVE_SKIRMISH5.SAV` |
| `skip_score_screen` | `bool` | Skirmish and multiplayer | `false` | Skips the [score screen](/systems/leaving-a-match/#score-screen) at the end |
| `write_statistics` | `bool` | Multiplayer | `false` | Writes [`stats.dmp`](/formats/stats-dmp/). Has no effect for an observer |
| `game_id` | `uint32` | Multiplayer | `0` | Number of the match for `stats.dmp` |
| `map_hash` | `string` | Multiplayer | Not in the file | Hash of the map for `stats.dmp`. The game copies it without a check |
| `map_name` | `string` | Skirmish and multiplayer | The name in the map | Name of the map for the replay and `stats.dmp` |
| `game_mode` | `string` | Skirmish and multiplayer | Not in the file | Name of the game mode for the replay |
| `load_screen` | `LoadScreen` | All | The usual picture | Picture while the map is loaded, see below |
| `difficulty_name` | `string` | Missions | The usual name | Name of the difficulty in the message at the start of a mission, up to 31 bytes. The usual one depends on `CampaignComputerDifficulty` |

The player's own setting for [autosaves](/systems/game-options/#autosaves) isn't used. The interval starts again after every save of another kind and after loading. In multiplayer, there are no more saves after a player has left or lost the connection, until a save of the match is loaded. After the fifth file, the game begins with the first again. For `next_campaign_autosave` and `next_skirmish_autosave`, a number above `4` is treated as `0`. The game rejects the request if one of the three autosave fields is above 2,147,483,647.

A `stats.dmp` can't be larger than 65,535 bytes. If a very long `map_name` or `map_hash` makes it larger, the game doesn't write it, or the file is damaged. Keep both short.

`LoadScreen` has these fields:

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `image` | `string` | The usual picture | PCX file, up to 259 bytes for the path |
| `x`, `y` | `optional sint32` | The usual place | Place of the text or progress bars, in pixels from the left and upper edges of the picture |

The game shows the picture in the center of the screen. In a mission or skirmish, the first line of the loading text begins at `x` and `y`, and the other lines follow below it. In multiplayer, the bar of the first player has its center there, and each further bar is 10 pixels below the one before. Set both to `1` or more, or the game uses neither.

If the picture is missing, the game uses its own, and the debug log has the line `The load screen <file> is missing.` If the file isn't a valid PCX, the screen can be black. The picture is also used after a restart, for the next missions, and after a restart from a saved game.

### Network

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `port` | `sint32` | Required | UDP port of this computer, `1` to `65535`. With a `tunnel`, its number there |
| `peers` | list of `Peer` | Required, except when a single human continues a multiplayer save | One entry for each other human, including observers, but not for this computer or an AI |
| `tunnel` | `Tunnel` | Direct connection | Server through which all players are connected |
| `connect_timeout` | `uint32` | `57600` | Milliseconds that the game waits on the loading screen while no player makes progress. After that, all players who aren't ready are dropped |
| `reconnect_timeout` | `uint32` | `38400` | Milliseconds that the game waits for the others when the match can't go on without them |
| `protocol`, `frame_send_rate`, `max_ahead` | `uint32` | | Not used by the game |

`Peer`:

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `player` | `uint32` | `0`, the first player | Position in the list of players |
| `address` | `string` | Required without a `tunnel` | IPv4 address, such as `192.168.0.12`. Not used with a `tunnel` |
| `port` | `sint32` | Required | UDP port of this player, `1` to `65535`. With a `tunnel`, the player's number there |

`Tunnel`:

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `address` | `string` | Required | IPv4 address of the server |
| `port` | `uint32` | Required | UDP port of the server, `1` to `65535` |

An address has to have four numbers with dots between them. Names of computers, IPv6 and `0.0.0.0` are rejected, so the launcher has to look up the address of a server name itself.

The number of a player at the tunnel can be from `-65535` to `65535`, but not `0`. The game only sends its lowest 16 bits, so `-1` and `65535` are the same.

The game rounds both waiting times down to a multiple of 16. The lowest is 960 and the highest 576,000 milliseconds, and `0` means the default. Give all computers the same times, because the game doesn't check this. If `reconnect_timeout` runs out before the first frame, or while the players wait for each other after loading a save during the match, the match ends. Otherwise, the game drops the player who is furthest behind and waits again. The players see [a window](/systems/reconnect-dialog/#waiting-for-a-player) in the meantime.

### Recording

The game records every new skirmish and multiplayer match as a replay. It doesn't record missions, loaded games and replays.

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `enabled` | `optional bool` | `true` | With `false`, the game records nothing |
| `file_out` | `string` | A new file in `Replays`, see below | The replay file. A relative path starts at the user folder. The game creates a missing folder and overwrites an old file. It can't be the map |
| `package` | `string` | Empty | Name of the mod or package. The game only copies it to the replay |
| `package_version` | `string` | Empty | Its version, also only copied |
| `files` | list of `FileHash` | Empty | Files of the installation, each with a `path` and a `hash`. The game only copies them, so that a launcher can compare them before it plays the replay |
| `embed_map` | `optional bool` | See below | `true` stores the map in the replay, `false` doesn't |

Without `file_out`, the file is in the folder `Replays` of the user folder. Its name has the local time at the start and the name of the map, such as `2026-11-21 18-05-09 Tread Lightly.cncr`. The game replaces characters that Windows doesn't allow in file names with `_`, and adds ` (2)`, ` (3)` and so on if the name is already taken. It never deletes these files.

If the player restarts a skirmish, a new replay begins. With `file_out`, it overwrites the one before.

Without `embed_map`, the replay contains the map unless that is in a MIX file. A [random map](/systems/map-generation/) that the game generates is never stored.

The format is described in [`REPLAY-FORMAT.md`](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/replay/REPLAY-FORMAT.md) in the OpenTS repository. A replay also has the [statistics](/formats/launch-request/#statistics) of all houses. There, `types` lists all types from the rules. If the game crashes, the end of the file is missing, and with it the statistics and usually the last seconds of the match. The rest can still be read.

### Load

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `save` | `string` | Required | Name of the file in [`Saved Games`](/formats/save-games/). Rejected with `/`, `\` or `:` |
| `session` | [`Session`](/formats/launch-request/#session) | All defaults. Required for a multiplayer save | Settings of this computer |
| `network` | [`Network`](/formats/launch-request/#network) | Required for a multiplayer save | Connection to the other players |
| `players` | list of [`Player`](/formats/launch-request/#players) | Required for a multiplayer save | The humans who continue the match |
| `game_speed` | `optional sint32` | See below | Game speed, `0` (fastest) to `6` (slowest) |
| `anonymous` | `bool` | `false` | The same as in `game`. A save doesn't contain it, so set it again |

The type of game, the map, the options and all houses come from the save. The game rejects a save that is missing, that is from another version of the game, or from a LAN game that was started in the menu. If the file is damaged further inside, the result has the code `3`.

**Always set `game_speed` for a mission or skirmish.** Without it, the game runs at the fastest speed, and not at the one from the save.

`next_campaign_autosave` and `next_skirmish_autosave` have no effect here, because the save contains the next file. `load_screen` and `difficulty_name` are only used after a restart or in the next mission. The other fields of `session` work as in `play`.

For a mission or skirmish, `players`, `network`, `local_player` and `host` aren't used.

#### Multiplayer saves

- Each computer loads its own save, which it wrote itself during the match.
- `players` has 1 to 8 entries and has to be the same on all computers. `local_player` and `peers` use the positions in this list. Each player in `players` except the one at `local_player` needs a `Peer`.
- Each player needs the same `name` as in the match, with 1 to 63 bytes. The game treats uppercase and lowercase letters from A to Z as equivalent. No two players can have the same name.
- `observer` also has to be the same as in the match.
- `country` and `color` have no effect, but the game rejects numbers that aren't in the rules. `-1` always works. `human`, `start`, `ai_level` and `allies` aren't used.
- The AI takes over the house of a human who isn't in `players`. If an observer is missing, nothing changes.

If a player isn't in the save, `observer` is different or the save is from another player, the result has the code `3`.

The match starts at the speed from the save. The `game_speed` of the player with the lowest house number who isn't an observer then applies to everyone, and the others have no effect. If this player's request has none, the speed doesn't change. So send the same `game_speed` to everyone.

The waiting times come from `network` and not from the save.

### Picture

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `map_path` | `string` | Required | The map or mission, up to 259 bytes. See [File paths](/formats/launch-request/#file-paths) |
| `out_path` | `string` | Required | The PNG file. Its folder has to exist, and an old file is overwritten |
| `game` | [`Game`](/formats/launch-request/#game) | One observer, see below | Players and options |
| `view_player` | `optional uint32` | `0` | Position in the list of players of the human for whom the picture is drawn |
| `shroud` | `PictureShroud` | `0` | `0` shows everything. `1` shows only what the player from `view_player` has explored, and is rejected if that is an observer |
| `area` | `PictureArea` | `0` | `0` draws the playable area ([`LocalSize`](/keys/localsize/)), `1` the whole map |
| `frames` | `uint32` | `0` | Number of frames that the game runs before it draws the map |

[Map picture settings](/formats/picture-ini/#picture) describes what the picture shows. While the game makes it, there is no window and no message.

`game` works as in `play`, with these differences:

- `kind` has to be `2` or `3`. All players are on this computer, so `3` has no network.
- Without a `seed`, the game uses `1`, so that the picture is always the same.

Without `game`, a multiplayer map has only an observer, and no starting units, random crates or fog.

If the map is [drawn as a mission](/formats/picture-ini/#missions), `game` and `view_player` have no effect, and a `shroud` of `1` shows what the player's house has explored.

### Replay

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `file` | `string` | Required | The replay |
| `map_path` | `string` | See below | The map, for a replay that doesn't contain it |
| `watch_player`, `free_view`, `start_frame` | `optional uint32`, `bool`, `uint32` | | Not possible in this version. The request is rejected if one of them is set |
| `load_screen` | `LoadScreen` | | Not used by the game |

The replay starts at its first frame, at the speed of the recorded match. [Replays](/systems/replays/) describes what the person watching sees and can do. The game records nothing and writes no saves.

Only replays from OpenTS with the same data version can be played, and no replays of missions. A replay from another build with this data version is played too. The result then has `different_build`.

The game uses the first of these maps that is the recorded one, with exactly the same content:

1. the map in the replay
2. `map_path`
3. the path in the replay, if it is relative and has no `..`

If none of them is the recorded one, it uses the first that exists, and the replay may play out differently.

If the game goes differently than the recorded match, the replay continues, a message tells the person watching, and the result has `unverified`. At the first frame with a different checksum, the game writes an [out-of-sync report](/using/out-of-sync-reports/).

At the end of the replay, the game stays open until the person watching leaves, and only then writes the result. A replay whose end is missing after a crash plays up to its last complete frame. If the file is damaged further inside, it ends there, and the result has the code `5`.

### Verify

| Field | Type | If it is missing | Contents |
| --- | --- | --- | --- |
| `file` | `string` | Required | The replay |
| `out_path` | `string` | Not saved | While the game plays the replay, it records it again. This is the file for the new recording. An old file is overwritten, but it can't be the replay itself or its map |
| `map_path` | `string` | As for a `replay` | The map, for a replay that doesn't contain it |

This plays a replay as fast as the computer can and checks that the game plays out as it was recorded. There is no window and no message. The maps are the same as for a `replay`, and so are the replays that can be played.

First, the game checks the seals in the file, which are checksums for blocks of 900 frames. If the start of the match, its orders, its checksums or the defeated players were damaged or changed after the recording, the result has the code `5`. Then it plays the replay and stops at the first of these differences:

| Difference | Result code |
| --- | --- |
| The game is different before the first frame | `7` |
| The checksum of a frame is different | `8` |

At the end, it compares two more things:

| Difference | Result code |
| --- | --- |
| An order was carried out here but rejected in the recording, or the other way round | `10` |
| A seal of the new recording is different | `9` |

A replay whose end is missing is checked up to its last complete frame. If the seals have a version that the game doesn't know, it doesn't compare them. With code `8`, the game also writes an [out-of-sync report](/using/out-of-sync-reports/).

## Result file

The game tries to delete the file at `result_path` after it has read the request, and writes the new one when it exits. It creates missing folders. It first writes `<result_path>.tmp` and then renames it, so the launcher never sees half a file.

After a crash, the game writes the file too, unless:

- its folder doesn't exist yet
- its path, including the user folder, is longer than 255 bytes
- the result is larger than 65,536 bytes without `crash_path`, for example because of a very long `request_id`. If only the [statistics](/formats/launch-request/#statistics) make it that large, the game writes the file without them

Only `-LAUNCH` writes a result file, but not [`-SPAWN`](/using/command-line/#spawn), the picture options, `-REPLAY` or `-VERIFYREPLAY`.

| Field | Type | Contents |
| --- | --- | --- |
| `request_id` | `string` | The text from the request |
| `code` | `ResultCode` | See [Result codes](/formats/launch-request/#result-codes) |
| `message` | `string` | The reason in English if `code` isn't `1`. For a `verify` with the code `1`, what was checked. Only the first mistake is in it. It is for people, and the text can change in later versions, so don't let the launcher depend on it |
| `scenarios` | list of `ScenarioResult` | One entry for each mission or match, in order. Empty for a `picture`, a `replay` and a `verify` |
| `output_path` | `string` | Full path of the picture after a `picture` that worked |
| `crash_path` | `string` | Full path of the folder with the [crash report](/using/crash-reports/) after a crash |
| `different_build` | `bool` | The replay was recorded by another build, or with other rules, art or AI files. This can be the reason for a difference |
| `unverified` | `bool` | Only for a `replay`: the start, a checksum or the result of an order was different, or an order couldn't be carried out |
| `mismatch_frame` | `optional uint32` | First frame with another checksum. With code `9`, the last frame of the first block that is different. With code `10`, the frame of the first order that is different |
| `statistics_path` | `string` | Full path of [`stats.dmp`](/formats/stats-dmp/), or empty if the game didn't write it. |

As usual in proto3, a field with the value `0`, `false` or an empty text isn't in the file. Fields with `optional` are the exception: they are there even if they are `0`.

### Result codes

| `code` | Name | Meaning |
| --- | --- | --- |
| `1` | `RESULT_CODE_OK` | The picture was made, the replay was played, the replay to verify plays out as recorded, or at least one mission or match was started. How it ended is in `scenarios`. If the outcome there is `7`, the match ended before its first frame |
| `2` | `RESULT_CODE_REJECTED` | The game rejected the request and started nothing. Also if this version can't play the replay |
| `3` | `RESULT_CODE_FAILED` | The request was correct, but something else went wrong: the map or the save couldn't be loaded, the players don't match the save, the network couldn't be opened, the picture couldn't be made, or a folder from `-USERDIR` or [`-DATADIR`](/using/command-line/#data-directory) can't be used |
| `4` | `RESULT_CODE_CRASHED` | The game crashed |
| `5` | `RESULT_CODE_UNREADABLE` | The replay is missing, isn't a replay or is damaged. For a `verify`, also if it was changed, contains an order that this version can't carry out, or has no checksums |
| `6` | `RESULT_CODE_MAP_MISSING` | The replay doesn't contain its map, and it wasn't found |
| `7` | `RESULT_CODE_START_MISMATCH` | For a `verify`, the game was different before the first frame, so the map or the game files aren't the recorded ones. Otherwise, the [loaded games](/systems/reconnect-dialog/#scenarios-dont-match) of the players were different, so the multiplayer match ended before its first frame |
| `8` | `RESULT_CODE_HASH_MISMATCH` | Only for a `verify`: the checksum of a frame is different |
| `9` | `RESULT_CODE_SEAL_MISMATCH` | Only for a `verify`: the checksums are the same, but not the seals |
| `10` | `RESULT_CODE_ORDER_MISMATCH` | Only for a `verify`: the checksums are the same, but an order was only carried out in one of the two games |

### Missions and matches

A restart and each next mission of a campaign add an entry to `scenarios`. A saved game from the request is the first entry. If the player loads another save during the game, there is no new entry.

| Field | Type | Contents |
| --- | --- | --- |
| `map_path` | `string` | Name of the map in capital letters, with the folder if the request had one |
| `outcome` | `GameOutcome` | See [Outcomes](/formats/launch-request/#outcomes) |
| `completed` | `bool` | `true` if the mission or match was won or lost, even if this player was an observer |
| `last_frame` | `optional uint32` | Number of the last frame that the game ran, counted from `0` at the start of the mission or match. Missing for outcome `7` and for a mission or match that crashed |
| `replay_path` | `string` | Full path of the [replay](/formats/launch-request/#recording), or empty if there is none |
| `not_recorded` | `NotRecorded` | Why there is no replay. `1`: `enabled` is `false`, or it is a mission. `2`: a saved game was loaded. `5`: the file couldn't be written, or `file_out` is the map. `0` if there is a replay |
| `house` | `optional uint32` | Number of this player's house in `statistics`. Missing in the cases listed under [Statistics](/formats/launch-request/#statistics) |
| `elapsed_micros` | `optional uint64` | Playing time in microseconds, without pauses. Missing in the same cases as `house` |
| `statistics` | `Statistics` | See [Statistics](/formats/launch-request/#statistics) |

### Outcomes

| `outcome` | Name | Meaning |
| --- | --- | --- |
| `0` | `GAME_OUTCOME_UNKNOWN` | The game crashed, or this player was an observer. Observers get `0` in place of `1`, `2` and `4` |
| `1` | `GAME_OUTCOME_WON` | The player won |
| `2` | `GAME_OUTCOME_LOST` | The player lost |
| `3` | `GAME_OUTCOME_DRAW` | Only for a house in the [statistics](/formats/launch-request/#houses) |
| `4` | `GAME_OUTCOME_ABORTED` | The player restarted or left the game, canceled the [wait for other players](/systems/reconnect-dialog/#cancel) during a match, or a multiplayer save couldn't be loaded during a match |
| `5` | `GAME_OUTCOME_DESYNC` | The match [went out of sync](/systems/reconnect-dialog/#out-of-sync-games) and ended because of it, a [packet was received too late](/systems/reconnect-dialog/#packet-received-too-late), or a save that was loaded during the match was different on the computers |
| `6` | `GAME_OUTCOME_CONNECTION_LOST` | The other players [voted this player out](/systems/reconnect-dialog/#voting-a-player-out), or didn't answer after a save was loaded during the match |
| `7` | `GAME_OUTCOME_NOT_STARTED` | A multiplayer match ended before its first frame: another player didn't answer, this player canceled the wait or was voted out, or the loaded games were different |

If the host [continues](/systems/reconnect-dialog/#continue) a match that is out of sync, the outcome says how the rest of the match ended.

A computer that loses its own connection can't tell this from all others being gone. It drops them and the player plays on alone, so the outcome says how this game ended and isn't `6`. To find out who really won a match, compare the results of all players.

### Statistics

`statistics` contains the numbers of all houses, not only of this player. It doesn't depend on `write_statistics`, which is only for [`stats.dmp`](/formats/stats-dmp/). There are no statistics if:

- the outcome is `7`
- the game crashed during this mission or match
- a saved game couldn't be loaded during it

If the game continues from a save, the numbers and `elapsed_micros` include the part before it.

Each computer writes what it saw. A player who leaves early only has the numbers up to that point.

| Field | Type | Contents |
| --- | --- | --- |
| `types` | list of `ObjectType` | The buildings, infantry, vehicles and aircraft that are in the `counts` of at least one house |
| `houses` | list of `HouseStatistics` | All houses of the map, in the order of their numbers |

An `ObjectType` has these fields. `icon` and `unscored` are never set:

| Field | Type | Contents |
| --- | --- | --- |
| `category` | `ObjectCategory` | `1`: building, `2`: infantry, `3`: vehicle, `4`: aircraft |
| `index` | `uint32` | Position in its list in the rules, such as `[VehicleTypes]`, counted from `0` |
| `id` | `string` | Name of its section, such as `SMECH` |
| `name` | `string` | The name that the player sees |
| `cost` | `sint32` | Its `Cost` |
| `naval` | `bool` | Its `Naval`. Only for vehicles and buildings |
| `insignificant` | `bool` | Its `Insignificant`. These types are only in `counts`, and all other numbers leave them out |

### Houses

A `HouseStatistics` has these fields:

| Field | Type | Contents |
| --- | --- | --- |
| `house` | `uint32` | Number of the house. It is the same on all computers |
| `name` | `string` | Name of the player as the game shows it. In a quick match, this is a text such as `Player 1`. In a mission and for neutral houses, it is the name of the country |
| `country_name` | `string` | Name of the country's section, such as `GDI` |
| `color` | `sint32` | Position in [`[Colors]`](/formats/rules-registries/#colors), counted from `0` |
| `start` | `sint32` | Starting position, counted from `0`, or `-1` if it has none |
| `allies` | list of `uint32` | Numbers of the houses that it was allied with at the end |
| `outcome` | `GameOutcome` | See below |
| `leave` | `LeaveReason` | `1`: the player surrendered or left. `2`: the player lost the connection, was voted out, or wasn't there when a saved game was continued. Otherwise `0` |
| `final` | `HouseSample` | The [numbers at the end](/formats/launch-request/#numbers-at-the-end) |
| `counts` | list of `TypeCount` | The [numbers for each type](/formats/launch-request/#numbers-for-each-type) |
| `kills` | list of `HouseKills` | How many `units` and `buildings` of another `house` it destroyed. Only houses with at least one |
| `crates` | list of `CrateCount` | How many crates it picked up. `id` is the name in `[Powerups]`, such as `Money`, and `count` is the number |
| `role` | `HouseRole` | `1`: human, even if the AI took over after the player left. `2`: AI. `3`: observer. `4`: neutral |
| `score_line` | `optional ScoreLine` | The numbers from the [score screen](/formats/launch-request/#score-screen) |

In a mission, only the player's house has an `outcome`, and only if the mission was won or lost. In a skirmish or multiplayer match, it is one of these:

| `outcome` | Meaning |
| --- | --- |
| `0` | It is a neutral house or an observer, or the match ended before it was decided and the house could still win |
| `1` | The house won. In a multiplayer match, a defeated player wins too if a human ally isn't defeated |
| `2` | The house was defeated, or the player left |
| `3` | The match was decided, but this house and an enemy were both still alive. For example, the player lost a skirmish, and two AIs who are enemies are left |

#### Numbers at the end

These are the fields of `final`. All except `house` and `defeated` are `optional`, but only `earned` is always missing. "Units" are infantry, vehicles and aircraft.

| Field | Type | Contents |
| --- | --- | --- |
| `house` | `uint32` | Number of the house |
| `credits` | `sint64` | Credits without the Tiberium in storage |
| `stored_value` | `sint64` | Value of the Tiberium in refineries and silos |
| `spent` | `sint64` | Credits spent since the start. Refunds aren't subtracted |
| `power_output`, `power_drain` | `sint32` | Power that its buildings produce and use |
| `vehicles`, `infantry`, `aircraft`, `buildings` | `uint32` | What it still has, including units in transports |
| `army_value`, `building_value` | `sint64` | The `Cost` of all its units, and of all its buildings |
| `units_killed`, `buildings_killed` | `uint32` | Buildings and units of other houses that it destroyed, even those of allies. Captured ones don't count |
| `units_lost`, `buildings_lost` | `uint32` | Its buildings and units that were destroyed, regardless of who destroyed them. Sold and captured ones don't count |
| `units_built`, `buildings_built` | `uint32` | What it produced. Units from crates, triggers or drop pods, and those that come with a building, don't count |
| `score` | `sint64` | Points for harvested Tiberium, and for everything that it destroyed or captured |
| `defeated` | `bool` | `true` if it is defeated |

#### Numbers for each type

`counts` has an entry for each type and kind with a `count` above `0`. `category` and `index` are the same as in `types`.

| `kind` | Name | What is counted |
| --- | --- | --- |
| `1` | `COUNT_KIND_BUILT` | Produced |
| `2` | `COUNT_KIND_KILLED` | Destroyed, of other houses |
| `3` | `COUNT_KIND_LOST` | Its own that were destroyed |
| `4` | `COUNT_KIND_CAPTURED` | Captured buildings |
| `5` | `COUNT_KIND_REMAINING` | Left at the end |

#### Score screen

`score_line` is only there after a skirmish or multiplayer match that was won or lost, even if the player didn't see the screen. Neutral houses and observers don't have it.

| Field | Type | Contents |
| --- | --- | --- |
| `score` | `sint64` | The `score` from `final`, but at least `0`. A house that isn't defeated also gets half of the other houses' average score, at least `100`. If a winner still has fewer points than a loser, the screen shows a random higher score for the winner, which isn't in the file |
| `kills` | `uint32` | Destroyed units and buildings, even its own, and captured ones |
| `losses` | `uint32` | Units and buildings that were destroyed or captured |
| `economy` | `uint32` | Credits spent, in percent of the house that spent the most |

### No result file

If the process has ended without a result file, one of these is the reason:

- The game couldn't open the request, or `result_path` was empty, couldn't be read or was another file from the request.
- Another copy of the game was running, and `-MULTIINSTANCE` was missing.
- The command line had [`-?`](/using/command-line/#help) or an unknown letter after `-X`. The game then doesn't read the request.
- `Language.dll` is missing.
- There wasn't enough space on the drive and the player didn't want to continue, or the game couldn't open a window or use the graphics card.
- The game couldn't write the file. The debug log then has the line `[Launch] Couldn't write the result file <path>.`
- The process was ended from outside, for example in the Task Manager, or the [crash](/formats/launch-request/#result-file) couldn't be reported.

If the old file is write-protected or open in another program, the game can't delete or replace it. So the launcher should compare the `request_id`.

## Errors

The game rejects a request with a mistake as a whole. It then starts nothing and changes no settings. With a `result_path`, the reason is only in the result file and the debug log. Without one, the game also shows it in a message box. For a `picture` or a `verify`, or if the command line has one of the picture options or [`-VERIFYREPLAY`](/using/command-line/#verify-replay), it never opens a message box, and writes the reason to the Command Prompt from which it was started.

The debug log has these lines:

| Line | Meaning |
| --- | --- |
| `[Launch] Read the launch request from <file>.` | The file could be read. The players, options, network and save haven't been checked yet |
| `[Launch] Starting <map> with session identity <number>.` | The request was accepted, and the game starts the map or the connection. The number is calculated from `game`, so it should be the same on all computers |
| `[Launch] Loaded the saved game <save>.` | A saved game was loaded |
| `[Launch] The launch request was rejected: <reason>` | Nothing was started, because the request has a mistake or this version can't play the replay |
| `[Launch] The launch failed: <reason>` | The request was accepted, but the picture couldn't be made, the replay didn't play out as recorded, or something went wrong before the game was started |

These reasons are about the file as a whole:

| Reason | Meaning |
| --- | --- |
| `The launch request <file> is missing or can't be read.` | The path in `-LAUNCH=` is wrong, or the file can't be opened. A relative path starts at the game's folder |
| `The file isn't a valid launch request.` | The file is damaged, larger than 1,048,576 bytes, not a Protocol Buffers message, or has more than 64 players or peers |
| `The launch request has version <n>, but this version of the game needs version 1.` | `version` is missing or wrong |
| `The launch request doesn't contain anything that this version can start.` | `play`, `load`, `picture`, `replay` and `verify` are all missing |
| `The launch request contains text that isn't valid UTF-8.` | A text field has another encoding, such as Windows-1252 |
| `result_path is the same file as another file in the request.` | Use a separate file for the result. It would replace the map, the save, the replay or the picture |
| `-LAUNCH= can't be used together with <option>.` | The command line also has `-SPAWN`, `-PICTUREMAP=`, `-PICTUREOUT=`, `-PICTURE=`, `-REPLAY=`, `-VERIFYREPLAY=`, [`-TIME=`](/using/command-line/#tournament-time) or `-SEED` |

All other command line options work together with `-LAUNCH`, except for `-?` and wrong `-X` options, which [end the game first](/formats/launch-request/#no-result-file).

The rest of the reasons name the field or the player. Players are counted from `0` there. If there are several mistakes, only the first one is reported.

Even with a `result_path`, the player has to close some messages before the game exits. A `picture` and a `verify` show none of these:

- the map can't be loaded
- another player doesn't answer
- the loaded games are different
- the game crashed

### Exit codes

They are the same with [`-SPAWN`](/using/command-line/#spawn), [`-REPLAY`](/using/command-line/#replay), [`-VERIFYREPLAY`](/using/command-line/#verify-replay) and the picture options, which write no result file.

| Exit code | When |
| --- | --- |
| `0` | The [result code](/formats/launch-request/#result-codes) is `1`. Also if another copy was running or `Language.dll` is missing |
| `1` | The game has written or would write any other result code. Also if the command line had `-?` or a wrong `-X` option |

## Encoding

A launcher that uses a normal Protocol Buffers library only needs the first list:

- The file can have up to 1,048,576 bytes.
- Fields with `optional` in the schema can be missing or `0`, and the game knows the difference. Set `local_player`, for example, even if it is `0`. All other fields are treated as `0`, `false` or empty if they are missing.
- The game ignores unknown fields without a message, except for options with an unknown `key`. So if a launcher uses new fields that this version of the game doesn't know, the game can start without these settings. Many messages of the schema reserve the numbers from 100 to 199.
- All texts have to be valid UTF-8. Limits are in bytes, not letters. A `name` that is too long is rejected. `map_path` and `image` are cut after 259 bytes and `difficulty_name` after 31, which can break the last letter.
- `players` and `peers` can't have more than 64 entries, even where the game doesn't use them.

A program that writes the bytes itself needs the field numbers from the [schema](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/launch/launch.proto), and also has to know this:

- `seed` is a `fixed32` with the wire type 5, and not a varint. `sint32` and `sint64` use the ZigZag encoding.
- `allies` and `global_flags` can be packed or not.
- If a field that isn't a list is there twice, the last one is used. Two copies of a message such as `session` aren't merged, unlike in most libraries. The same goes for two of `play`, `load`, `picture`, `replay` and `verify`, and for two values in an option.
- A field with the wrong wire type is ignored. The old wire types for groups, a field number of `0` or above 536,870,911, a varint of more than 10 bytes or 64 bits, and any length that goes past the end make the whole file unreadable.
- For a `uint32` or `sint32`, only the lowest 32 bits of the varint are used. Every `bool` except `0` is `true`.

## Versions

The only version is `1`. The game rejects all others, including a missing `version`. The message of this rejection is the only place where the game says which version it needs.

`version`, `result_path` and `request_id` will have the same meaning in every later version. So the launcher normally gets a result file even if the game is too old for the request. Even if the rest of the file is damaged, the game uses `result_path` and `request_id` as long as it can read them.

A saved game only works with the version of the game that wrote it.
