---
format_id: save-games
title: Save games
summary: Where saved games are, which names they have, and how a client can list and load them.
kind: binary
extensions:
  - .SAV
  - .NET
role: persistence
source_files:
  - code/autosave.cpp
  - code/conquer.cpp
  - code/deploymentconfig.cpp
  - code/desyncdlg.cpp
  - code/event.cpp
  - code/goptions.cpp
  - code/init.cpp
  - code/loaddlg.cpp
  - code/mainloop.cpp
  - code/mpload.cpp
  - code/netdlg.cpp
  - code/savefile.cpp
  - code/saveload.cpp
  - code/savemgr.cpp
  - code/savestream.cpp
  - code/savever.cpp
  - code/scenfile.cpp
  - code/abstract.cpp
  - code/objtype.cpp
  - code/unittype.cpp
  - code/ambient.cpp
  - code/voc.cpp
---

The game stores each saved game in one file, with the extension `.SAV` for missions and skirmishes and `.NET` for multiplayer. Only OpenTS writes and reads this format. A saved game normally only works with the version of OpenTS that wrote it. An update of OpenTS or a change of the mod can [affect older saves](/using/compatibility-and-saves/).

A client can [list the files](/formats/save-games/#listing-saves) and [start the game with one of them](/formats/save-games/#loading-from-a-client). It only needs the start of each file for the list.

## Files

All saved games are in the folder `Saved Games`. It is in the folder from [`-USERDIR`](/using/command-line/), or in the game's own folder without this option. The game never looks for saved games anywhere else, and creates the folder if it doesn't exist.

| File | Written by | Description in the list |
| --- | --- | --- |
| `SAVExxxx.SAV` | The save dialog. `xxxx` is a random hexadecimal number that isn't used yet, such as `0029`, up to `7FFF` | Entered by the player, up to 79 characters |
| `AUTOSAVE1.SAV` to `AUTOSAVE5.SAV` | Autosaves in missions | `Auto-Save 1: <name>`, with the number of the file |
| `AUTOSAVE_SKIRMISH1.SAV` to `AUTOSAVE_SKIRMISH5.SAV` | Autosaves in skirmishes | `Auto-Save 1: <name>`, with the number of the file |
| `QUICKSAVE.SAV` | Quick Save in missions | `Quick Save: <name>` |
| `QUICKSAVE_SKIRMISH.SAV` | Quick Save in skirmishes | `Quick Save: <name>` |
| `SVGM_000.NET` to `SVGM_999.NET` | All saves in multiplayer | `Multiplayer Game`, or `Multiplayer Game (Auto-Save)` for autosaves |
| `spawnSG.ini` | [Matches started with `spawn.ini`](/formats/save-games/#numbered-multiplayer-saves) | Not a saved game |

`<name>` is the `Name` in `[Basic]` of the map, up to 43 bytes, or `<none>` without one. In a campaign, a `Name` in [`mission.ini`](/systems/campaign-progression/) replaces it, or in `mission1.ini` for maps with [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/).

If the player saves over an entry in the list, the file keeps its name.

The folder also contains `.SED` files, which are the settings of [random maps](/formats/map-seed/).

The game writes a new save to a file with `.tmp` at the end, such as `QUICKSAVE.SAV.tmp`, and renames it when it is complete. So a client never finds an incomplete file under the final name, and the old save isn't lost if saving fails. If the game crashes while it saves, the `.tmp` file can be left behind.

:::danger
Don't give a saved game a name of more than 31 bytes, including the extension, or the game can crash when it lists the files. In UTF-8, a letter can have more than one byte.
:::

## Automatic saves

For missions and for skirmishes, the game uses [five files in turn](/systems/game-options/#autosaves). Each saved game contains the next autosave number for missions and the next one for skirmishes. The game resumes both sequences from those numbers after loading the save. A new game that a client starts begins with `AUTOSAVE1.SAV` or `AUTOSAVE_SKIRMISH1.SAV`, unless the client gives another number.

The trigger action [Create Autosave](/mapping/actions/taction-create-autosave/) uses the same files. It works even if autosaves are turned off, and also in LAN games, which have no other autosaves.

## Quick saves

There is one quick save for missions and one for skirmishes, and [Quick Save](/commands/quicksave/) replaces the last one of its type. [Quick Load](/commands/quickload/) loads it, but it is also in the normal list of saved games.

## Numbered multiplayer saves

In multiplayer, the computer of each player, including observers, writes its own file at the end of the same frame. The game uses the lowest number that isn't in the folder yet, so all players normally get the same number. When all 1,000 numbers are used, it replaces `SVGM_999.NET`.

The files of two players aren't interchangeable, because each one stores which player wrote it. To continue a match later, all players need their own file from the same save.

:::caution
Every new multiplayer match deletes all files from `SVGM_000.NET` to `SVGM_999.NET` and `spawnSG.ini`, even if it is a LAN game from the menu. If a file can't be deleted, for example because another program has it open, the numbers of the next saves can be different on each computer. Only a match that continues from a saved game keeps them. A client that offers older matches has to copy these files to another place first, and back before it loads one.
:::

If a new match was started with `spawn.ini`, the game copies this file to `spawnSG.ini` after the first successful save. A client can use the copy to continue the match. If the copy fails, the game tries again after the next save, and the [debug log](/using/debug-logging/) says so. For matches from a [launch request](/formats/launch-request/), there is no copy, so the client has to store the request itself.

A match can't be saved anymore after a player or observer has left or was removed. The Save button is then disabled, and autosaves stop too. Saving works again after a saved game of the match has been loaded, and in the next match.

If a player and a trigger or autosave save in the same frame, there is only one file, with the description of the first one.

## Loading during a match

While a multiplayer match is running, the [host](/systems/reconnect-dialog/#out-of-sync-games) can load one of its saves in the options menu, or [after an out-of-sync error](/systems/reconnect-dialog/#load-game). The list only shows files with the name `SVGM_nnn.NET`, from the same version and the same type of match (LAN or client). It only looks at the 32 newest `.NET` files, so older ones can be missing even if the Load button works.

All computers then count down 5 seconds and load the file with this number from their own folder. No save is written during this time. The players are matched by their names:

- Each player gets the base of the player with the same name. The game ignores differences in case for letters A to Z.
- The AI takes over the bases of players who aren't in the match anymore.
- Loading fails for all players if one of them isn't in the saved game, or is an observer now but was a player there, or the other way round.
- It fails only for one player if their file was written on another player's computer.

A player whose file is missing or can't be loaded sees `Error loading game!` and leaves the match. The others go on without them.

Before the match goes on, the computers compare some of what they have loaded, such as the positions of units. If it is different, the match ends with [`Scenarios don't match.`](/systems/reconnect-dialog/#scenarios-dont-match) Not every difference is found this way, so the match can also go out of sync later. The match continues at the game speed of the save.

## Listing saves

To list the saved games that the installed game can load, a client does the same as the game:

1. Read all files with the extension `.SAV` in `Saved Games`, and `SVGM_nnn.NET` for multiplayer.
2. Read the [header](/formats/save-games/#header) and the [field table](/formats/save-games/#field-table), and check the signature and the checksum. The rest of the file isn't needed.
3. Compare field `16` with the [version stamp](/formats/save-games/#version-stamp) of the game, and skip the file if they differ.
4. Show the description from field `2` and the date.

The game sorts the list by the modification time of the files, newest first, and shows this time as the date. Field `13` contains the time of saving, which doesn't change when the file is copied. There is no field for the time that was played.

The game skips hidden, system and temporary files, and those that it can't read. It doesn't check the content, so a file with damaged content is in the list and only fails when it is loaded.

A client should close each file after reading it. While another program has a save open, the game may not be able to replace it.

This Python script lists all saved games in a folder:

```python title="list_saves.py"
import struct, sys, zlib
from pathlib import Path

def read_fields(path):
    with open(path, "rb") as file:
        header = file.read(32)
        if len(header) < 32 or header[:4] != b"OTSV":
            return None
        version, flags, size, content = struct.unpack_from("<HHII", header, 4)
        if version != 1 or flags > 1:
            return None
        if size > 1048576 or content != 32 + size:
            return None
        table = file.read(size)
    checksum = struct.unpack_from("<I", header, 28)[0]
    if zlib.crc32(header[:28] + table) != checksum:
        return None
    fields, pos = {}, 0
    while pos < len(table):
        number, kind, size = struct.unpack_from("<HHI", table, pos)
        if pos + 8 + size > len(table):
            return None
        fields.setdefault((number, kind), table[pos + 8:pos + 8 + size])
        pos += 8 + size
    return fields

def number(fields, field):
    value = fields.get((field, 2), b"")
    return int.from_bytes(value, "little") if len(value) == 4 else None

folder = Path(sys.argv[1])
files = [*folder.glob("*.SAV"), *folder.glob("SVGM_[0-9][0-9][0-9].NET")]
for path in sorted(files):
    try:
        fields = read_fields(path)
    except (OSError, struct.error):
        continue
    if fields and number(fields, 16) is not None:
        stamp = number(fields, 16)
        game = number(fields, 102) or 0
        text = fields.get((2, 1), b"").decode("utf-8", "replace")
        print(path.name, f"{stamp:08X}", game, text, sep=" | ")
```

Started with `python list_saves.py "Saved Games"`, it prints the file name, the version stamp, the type of game and the description:

```text
SAVE0029.SAV | 01000300 | 5 | Terraces
SVGM_000.NET | 01000300 | 4 | Multiplayer Game (Auto-Save)
SVGM_001.NET | 01000300 | 4 | Multiplayer Game (Auto-Save)
```

## Loading from a client

A client starts the game with a saved game through [`spawn.ini`](/formats/spawn-ini/) or a [launch request](/formats/launch-request/). This is all that a mission or skirmish needs in `spawn.ini`:

```ini title="spawn.ini"
[Settings]
LoadSaveGame=yes
SaveGameName=SAVE0029.SAV
GameSpeed=3             ; 0 to 6, 0 is the fastest and the default
```

- The file name includes the extension, but no folder. `spawn.ini` ignores a folder in front of it, and a launch request with `/`, `\` or `:` in the name is refused.
- For a multiplayer save, the client also has to give the players and the network settings again. Each player must have the same name as before, with 1 to 63 bytes, and every name can only be there once.
- The country and color of each player come from the save, but the ones that the client gives must be valid or `-1`.
- A client can't load a save of a LAN game from the menu (type `3`). The game refuses it.
- The client should always set the game speed. In multiplayer, the match starts with the speed of the save and then changes to the one that was set for the player with the lowest house number who isn't an observer. So set the same one for all players.
- In multiplayer, the bases are given to the players as when [loading during a match](/formats/save-games/#loading-during-a-match), and the computers compare what they have loaded in the same way.

If a mission or skirmish is loaded in the menu, it continues at the speed that the player has set in the options. The missions after a loaded one have the difficulty of the save.

## Version stamp

The game only loads a save if field `16` is the same as its own version stamp. Compare it as an unsigned 32-bit number:

```text
stamp = serial × 16777216 + major × 65536 + minor × 256 + patch
```

Version 0.3.0 with the serial 1 has the stamp `16777984`, or `01000300` in hexadecimal.

The serial and the other three numbers are from 0 to 255. The developers increase the serial when a change affects the saved games or the simulation, and start at 0 again with a new version number. The game doesn't show the serial. For a build from source, it is `GameVersionSerial` in `code/saveload.cpp`. Otherwise, a client can use the stamp of a save that the installed game has just written. A label such as `-beta1`, the commit, and Win32 or x64 don't change the stamp.

## File format

A file consists of the header, the field table and the content, without gaps. All numbers are little-endian.

### Header

The header has 32 bytes:

| Offset | Size | Content |
| --- | --- | --- |
| 0 | 4 | Signature, `OTSV` |
| 4 | 2 | Format version, `1` |
| 6 | 2 | Flags. Bit 0: the content is compressed. All other bits are 0 |
| 8 | 4 | Size of the field table |
| 12 | 4 | Offset of the content, always 32 + size of the field table |
| 16 | 4 | Size of the content in the file |
| 20 | 4 | Size of the content after decompression |
| 24 | 4 | CRC-32 of the content as it is in the file |
| 28 | 4 | CRC-32 of bytes 0 to 27 of the header, followed by the field table |

Both checksums are the CRC-32 of ZIP, PNG and gzip.

### Field table

The fields follow one after another, without padding:

| Offset | Size | Content |
| --- | --- | --- |
| 0 | 2 | ID |
| 2 | 2 | Type |
| 4 | 4 | Size of the value |
| 8 | Size of the value | Value |

| Type | Value |
| --- | --- |
| `1` | UTF-8 text, without a zero byte at the end |
| `2` | Signed 32-bit number |
| `3` | Windows `FILETIME` in UTC, 8 bytes, low half first |

The game writes these fields in this order:

| ID | Type | Content |
| --- | --- | --- |
| `2` | `1` | Description, up to 127 bytes. The game cuts longer ones between two characters |
| `3` | `1` | Name of the player's country as the game shows it, up to 48 bytes. This isn't the ID of the country |
| `9` | `2` | Always `1` |
| `16` | `2` | [Version stamp](/formats/save-games/#version-stamp) |
| `12` | `3` | Time of saving |
| `13` | `3` | Time of saving |
| `10` | `3` | Time of saving |
| `18` | `1` | Always `SUN.EXE`, even if the program has another name |
| `100` | `2` | Scenario number |
| `101` | `2` | Number of the campaign, counted from `0`, or `-1` if the mission or match isn't part of one |
| `102` | `2` | Type of game: `0` mission, `3` LAN game from the menu, `4` multiplayer match started by a client, `5` skirmish. `1`, `2` and `6` aren't used |

Look for fields by their ID and type, not by their position, and ignore unknown ones. The IDs `4` and `8` are reserved. If a field is there twice, the first one is used. A number that doesn't have 4 bytes, or a time that doesn't have 8, is treated as missing. Missing text is empty, and a missing number is `0`, or `-1` for the campaign. Without field `16`, the game refuses the file.

### Content

The content is a single block with the state of the game. It is compressed with LZO1X-1 if this makes it smaller. Otherwise it is stored as it is, and bit 0 of the flags is `0`.

It contains the map, all units and buildings, the triggers, the options of the match, and most settings from the rules, but no graphics, sounds or music. With [`CarryScenarioFile`](/formats/opents-ini/#saved-games), it also contains the map file, except for random maps.

Clients shouldn't read or change the content, because its format can change with every stamp. [SAVE-FORMAT.md](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/SAVE-FORMAT.md) in the repository has the details for developers.

### Limits

The game doesn't write or read files above these limits:

| Part | Maximum in bytes |
| --- | --- |
| Value of a field | 65,536 |
| Field table | 1,048,576 |
| Content, both compressed and decompressed | 268,435,456 |

## Errors

After saving, the game shows one of these messages:

| Save | Success | Failure |
| --- | --- | --- |
| Save dialog | `Game saved.` | `Error saving mission!`, and normally also `The game could not be saved.` The dialog stays open |
| Quick save, or a player in multiplayer | `Game saved.` | `The game could not be saved.` |
| Autosave | `Game auto-saved.` | `The game could not be auto-saved.` |
| Create Autosave | Normally no message | `The game could not be auto-saved.` |

The save dialog also refuses an empty description with `You must enter a description!`. With less than 2 MB of free disk space, it doesn't open. The other saves don't check the disk space first.

When loading fails in the game, the player sees `Error loading game!`, or `No quick save to load.` after Quick Load if there is no quick save for this version. The [debug log](/using/debug-logging/) has the line `LOADING GAME [<file>]`, then `LOADING GAME [<file>] - Complete`, or `***** FAILED!` with one of these reasons:

| Reason in the debug log | Cause |
| --- | --- |
| `the file is missing` | The file doesn't exist or can't be opened |
| `the file is not a saved game` | The signature isn't `OTSV`, for example in saves of the original game, or the file has less than 4 bytes |
| `the file uses a format version this build does not read` | The format version isn't `1`, or an unknown flag is set |
| `the file is damaged` | A checksum or size is wrong, or the file is too short or too long |
| `there is not enough memory to read the file` | The computer doesn't have enough free memory |

If the file is for another version, or field `16` is missing, there is no `FAILED!` line. While the game lists the files, it writes `Saved game <file>: <reason>` for those that it can't read, but nothing for missing files and other versions.

The game checks all of this before it closes the mission or match that is running. If the file passes and loading fails later, the running one is lost. This happens, for example, if the save needs Firestorm and it isn't installed. After any failed attempt, the player should load another save or start a new game, because saving, Quick Save and Quick Load may not work until then.
