---
format_id: stats-dmp
title: Match statistics file
summary: The result of a multiplayer match, which the game writes for a client or ladder.
kind: binary
source_files:
- code/stats.cpp
- code/packet.cpp
- code/field.cpp
- code/queue.cpp
- code/mainloop.cpp
- code/housestats.cpp
- code/launch/launchini.cpp
extensions:
- .DMP
role: persistence
---

At the end of a multiplayer match, the game can write the file `stats.dmp`. A client reads it after the game has closed, for example to send the result to a ladder. The game only writes it for matches that a client has started, not for LAN games from the menu, skirmishes or missions.

The computer of each player writes its own file, and the files can be different. Observers don't get one. The format is the one that Westwood Online used for its results.

If you start the game with a [launch request](/formats/launch-request/), you only need this file for a ladder that expects it. The result file already has the [statistics](/formats/launch-request/#statistics) of all houses, even for missions and skirmishes.

## Getting the file

To get the file, the client does this:

1. Delete the old `stats.dmp`. The game doesn't delete it at the start of a match, so without a new file, the client would read the result of an earlier match.
2. Turn the file on in the [launch file](/formats/spawn-ini/) or the [launch request](/formats/launch-request/).
3. Read `stats.dmp` after the game has closed. If it doesn't exist, there is no result from this player. With a launch request, `statistics_path` in the result file is its path.

These are the settings for it:

| `[Settings]` in `spawn.ini` | Launch request | Default | What it does |
| --- | --- | --- | --- |
| `WriteStatistics` | `session.write_statistics` | `no` | `yes` turns the file on |
| `GameID` | `session.game_id` | `0` | A number for the match, in the field `IDNO` |
| `UIMapName` | `session.map_name` | Empty | The name of the map, in the field `SCEN` |
| `MapHash` | `session.map_hash` | Empty | Text that identifies the map, in the field `HASH` |

Use a different `GameID` for each match if the ladder has to recognize it.

The file is in the folder from [`-USERDIR`](/using/command-line/), or in the game's own folder without this option. It replaces an older one.

The game writes the file once per match, as soon as one of the [endings](/formats/stats-dmp/#endings) below happens. Later events aren't added. There is no file:

- if the game crashes or is closed by force before that
- if the player leaves the match because a [saved game can't be loaded](/formats/save-games/#loading-during-a-match)
- if the file would have more than 65,535 bytes. Keep `MapHash` and `UIMapName` short, because very long ones can also damage the file

If writing fails, for example because the disk is full, the file can be incomplete. The game doesn't try again. The [debug log](/using/debug-logging/) has one of these lines:

```text
Wrote <n> bytes of game results to <path>
The game results could not be written to <path>
The <n> byte game results packet is too large to write.
```

When a match continues from a saved game, the counts and the length include the part before it. The four settings above aren't in the saved game, so the client has to set them again.

## Example

This Python script reads the file and prints the result of each player:

```python title="read_stats.py"
import struct, sys

def read_stats(path):
    with open(path, "rb") as file:
        data = file.read()
    if len(data) < 4 or struct.unpack_from(">H", data)[0] != len(data):
        raise ValueError("incomplete file")
    fields, pos = {}, 4
    while pos < len(data):
        tag, kind, length = struct.unpack_from(">4sHH", data, pos)
        value = data[pos + 8:pos + 8 + length]
        if kind in (1, 2, 5, 6):
            value = int.from_bytes(value, "big", signed=kind in (1, 5))
        elif kind == 7:
            value = value[:-1].decode("utf-8", "replace")
        elif kind == 20:
            value = struct.unpack(f">{length // 4}I", value)
        fields[tag.decode("ascii")] = value
        pos += 8 + (length + 3) // 4 * 4
    return fields

stats = read_stats(sys.argv[1])
print("FINI", stats["FINI"], "OOSY", stats["OOSY"], "DURA", stats["DURA"])
for n in range(stats["PLRS"]):
    print(stats[f"NAM{n}"], stats[f"CMP{n}"], stats[f"INB{n}"])
```

After a match in which Bravo quit and Alpha won, `python read_stats.py stats.dmp` prints:

```text
FINI 1 OOSY 0 DURA 192
Alpha 256 (3, 2)
Bravo 528 (0, 0, 2)
```

The match took about 184 seconds, 192 × 0.96. Alpha got 3 of the first type of infantry and 2 of the second, and Bravo got 2 of the third.

## Layout

All numbers are big-endian. The file starts with 4 bytes, and the fields follow until the end of the file:

| Offset | Size | Content |
| --- | --- | --- |
| 0 | 2 | Size of the whole file in bytes, including these 4 |
| 2 | 2 | Always `0` |
| 4 | | Fields |

Each field has these parts:

| Offset | Size | Content |
| --- | --- | --- |
| 0 | 4 | Tag, 4 ASCII characters |
| 4 | 2 | Type |
| 6 | 2 | Length of the data in bytes, without the padding |
| 8 | Length | Data |
| 8 + length | 0 to 3 | Zero bytes, until the size of the field is a multiple of 4 |

| Type | Data |
| --- | --- |
| `1` | Signed 8-bit number |
| `2` | Unsigned 8-bit number. In this file, always `0` for no or `1` for yes |
| `5` | Signed 32-bit number |
| `6` | Unsigned 32-bit number |
| `7` | UTF-8 text with a zero byte at the end, which is included in the length |
| `20` | List of unsigned 32-bit numbers, or two of them for `DATE` |

Look for fields by their tag, not by their position. The game writes them in reverse order, so the last player comes first and `IDNO` is the last field.

## Match fields

| Tag | Type | Content |
| --- | --- | --- |
| `IDNO` | `6` | `GameID` |
| `SCEN` | `7` | `UIMapName`. If it is empty, the `Name` in `[Basic]` of the map, up to 43 bytes, or `<none>`. The last letter can be incomplete |
| `HASH` | `7` | `MapHash`. If it is empty, this field is missing |
| `FINI` | `2` | `1` if the file has a result, see [Endings](/formats/stats-dmp/#endings) |
| `OOSY` | `2` | `1` if the match was stopped, for example because it was out of sync, see [Endings](/formats/stats-dmp/#endings) |
| `DURA` | `6` | Length of the match in units of 0.96 seconds, rounded down. This is real time from the first frame of the match, including later waits for other players |
| `AFPS` | `6` | Frames of the match divided by `DURA`, rounded down. `0` if `DURA` is `0` |
| `PLRS` | `6` | Number of players in the file |
| `SPID` | `6` | [Number](/formats/stats-dmp/#player-fields) of the player whose computer wrote the file |
| `CRED` | `6` | Credits at the start |
| `UNIT` | `6` | The option for the number of units at the start. Players can get a different number |
| `TECH` | `6` | Tech level. After loading a saved game, it can be the default instead of the tech level used in the match |
| `AIPL` | `6` | Number of AI players in the options |
| `BASE` | `2` | Option for bases |
| `CRAT` | `2` | Option for crates |
| `TIBR` | `2` | Whether bridges can be destroyed. It has nothing to do with Tiberium |
| `SHAD` | `2` | Whether the shroud grows back. Clients can't set this, so it is normally `0` |
| `FLAG` | `2` | Capture the flag. Clients can't set this, so it is normally `0` |
| `SPED` | `1` | Game speed when the file was written, from `0`, the fastest, to `6` |
| `VERS` | `7` | `V` and the version of OpenTS, with a label if there is one, such as `V0.3.0` or `V0.3.0-beta1`. At most 30 bytes, without the zero byte |
| `DATE` | `20` | Modification time of the program file as a Windows `FILETIME` in UTC: first the low 32 bits, then the high 32 bits. Missing if the game can't find it out |
| `PROC` | `1` | Family of the processor from CPUID, without the extended family. `4` if the game can't find it out |
| `MEMO` | `5` | Memory of the computer in bytes. Don't use it, because it can be wrong with 2 GB or more |
| `GSKU`, `TRNY`, `PNGS`, `PNGR` | `6` | Always `0` |
| `TIME` | `5` | Always `0` |

`IDNO`, `CRED`, `UNIT` and `TECH` are unsigned. If `spawn.ini` has a negative number, the file has this number plus 4,294,967,296.

## Player fields

The file has these fields for each human player, including defeated ones. Observers and AI players aren't in it, and neither are players whose base the [AI has taken over](/systems/leaving-a-match/#takeover-by-the-ai).

The players are sorted by name, ignoring upper and lower case, and numbered from `0`. This number replaces the `?` in the tags, so `NAM0` is the name of the first player. Files that were written at different times can contain different players, so compare players by name, not by number.

| Tag | Type | Content |
| --- | --- | --- |
| `NAM?` | `7` | Name from the launch, even if the match hides the names. After loading, it has the capital letters of the name in the save |
| `CMP?` | `6` | [Result](/formats/stats-dmp/#results) |
| `LCN?` | `2` | `1` if the connection was lost, normally only if this ended the match, see [Endings](/formats/stats-dmp/#endings) |
| `SID?` | `6` | Country, as its position in `[Houses]`, counted from `0`. This is the number of `Side` in `spawn.ini`. For a random country, it is the one that the player got, and after loading, the one from the save |
| `COL?` | `6` | Color, normally as 2 × `Color` in `spawn.ini` + 1. For a random color, it is the one that the player got, and after loading, the one from the save |
| `TID?` | `6` | The same as the number of the player. This isn't a team |
| `BSP?` | `5` | Start position from `0` to `7`, or `-1` without one |
| `CRD?` | `5` | Credits when the file was written, including stored Tiberium |
| `IPA?` | `6` | IPv4 address, with the first part in the highest byte: `127.0.0.1` is `2130706433`. `0` for the player who wrote the file, and for everyone if the match uses a tunnel |
| `CID?` | `6` | Always `0` |
| `HRV?` | `6` | Value of the Tiberium that the player's harvesters have unloaded, in credits. Tiberium that didn't fit into the silos counts too |

The other player fields are [counts](/formats/stats-dmp/#counts).

## Results

`CMP?` has the first of these values that applies to the player:

| `CMP?` | Meaning |
| --- | --- |
| `8` | The file has no result (`FINI` is `0`). All players have this value |
| `2` | The connection was lost. If this ended the match, all undefeated players have it, not only the one with the problem |
| `528` | The player quit, even if they were already defeated |
| `512` | The player was defeated or surrendered |
| `256` | None of these. The player was still in the match when the file was written |

**A player with `256` has only won if `FINI` is `1` and `OOSY` is `0`.** In matches with AI players, not even this is certain, because the file can be written [before the match is over](/formats/stats-dmp/#endings).

The file doesn't contain teams. A defeated player who stays in the match has `512` even if their allies win, so a ladder has to know the teams from the client.

## Endings

In this table, a team is a group of undefeated human players who are allied with each other, or a single one without allies. AI players and observers aren't included.

| What happens | `FINI` | `OOSY` | `CMP?` |
| --- | --- | --- | --- |
| Only one player or one alliance is left, including AI players | `1` | `0` | `256` for the remaining players, `512` for defeated ones |
| All human players are defeated, but several AI players are left that aren't allied | `0` | `0` | `8` for all |
| A trigger on the map ends the match before that | Normally `0` | `0` | `8` for all if `FINI` is `0` |
| A player quits, and one team is left | `1` | `0` | `528` for the player who quit, `256` for the remaining team |
| The player who writes the file quits, and there is still more than one team, or none | `0` | `0` | `8` for all |
| A player is removed because of a lost connection or a vote, and one team is left | `1`, or `0` if another player was removed less than 60 seconds before | `0` | `2` for the removed player and the remaining team, or `8` for all if `FINI` is `0` |
| The player who writes the file is voted out, or clicks Cancel while waiting for others during the match | `0` | `1` | `8` for all |
| The match stops with `Scenarios don't match.`, `Other system not responding!` or `Packet received too late!` | `1` | `1` | `256` for everyone who is still in the match. Nobody has won |
| The player who writes the file chooses Quit after an [out-of-sync error](/systems/reconnect-dialog/#out-of-sync-games) | `1` | `1` | `256` for everyone who is still in the match. Nobody has won |

In the rows with `FINI` = `1`, players who quit or were removed earlier in the match have the values from [Results](/formats/stats-dmp/#results).

What this means for a ladder:

- `FINI` = `0` doesn't prove that a connection was lost. A player who quits while several teams are left also gets a file with `0`. The computers of the others write theirs later, so use those.
- `OOSY` = `1` doesn't prove that the match was out of sync.
- After a lost connection, the computers on both sides can write a file in which everyone has `2`. The files don't show whose connection was the problem.
- If the players choose Continue after an out-of-sync error, they play on separately, and the match can have a different winner in the file of each group. `OOSY` is `0` in these files.
- With AI players, the file is written as soon as a player leaves and one team is left, even if the match goes on against the AI. The remaining players have one of the values from the table, even if they lose later.
- If one player is allied with two others who aren't allied with each other, the number of teams can depend on the order of the players. Fixed teams avoid this.

`LCN?` is `1` for everyone who has `2` because the match ended this way. A player who was removed earlier, while more than one team was left, has `2` too, but `LCN?` is normally `0`. If `FINI` is `0` because two players were removed within 60 seconds, `LCN?` can be `1` although everyone has `8`.

## Counts

These fields have the type `20`. Each number is for one type of unit, building or crate:

| Tag | What is counted |
| --- | --- |
| `INB?`, `UNB?`, `PLB?`, `BLB?` | Infantry, vehicles, aircraft and buildings that the player got: at the start, by production, by capturing, from crates and from triggers |
| `INL?`, `UNL?`, `PLL?`, `BLL?` | Infantry, vehicles, aircraft and buildings that the player had when the file was written, including those in transports and in production. Infantry with [`Civilian=yes`](/keys/civilian/) isn't counted |
| `INK?`, `UNK?`, `PLK?`, `BLK?` | Infantry, vehicles, aircraft and buildings that the player destroyed, including their own and allied ones |
| `BLC?` | Buildings that the player captured |
| `CRA?` | Crates that the player picked up, by [crate type](/reference/enums/crate/) |

The first number is for the first type in the list, such as `[InfantryTypes]`, the second for the second type, and so on. In the lists of the rules, a type that is there twice only counts at its first place, and `none` doesn't count. The list ends after the last number that isn't `0`. All types after that have `0`, and an empty list, with the length 0, means `0` for all. A ladder needs the rules and the map of the match to know which type each number is for.

- In the first row, a unit or building is counted as soon as its production starts, even if it is canceled later. After it is captured, it is counted for the new owner too.
- Types with [`Insignificant=yes`](/keys/insignificant/) aren't counted in the first row. Destroyed buildings with this setting aren't counted either, but destroyed units are.
- Types with [`DontScore=yes`](/keys/dontscore/) aren't counted in the first, third or fourth row (`INB?`, `UNB?`, `PLB?`, `BLB?`, `INK?`, `UNK?`, `PLK?`, `BLK?` and `BLC?`), but are still counted in the second row (`INL?`, `UNL?`, `PLL?` and `BLL?`).

The numbers in `CRA?` are in this order: `Money`, `Unit`, `HealBase`, `Cloak`, `Explosion`, `Napalm`, `Squad`, `Darkness`, `Reveal`, `Armor`, `Speed`, `Firepower`, `ICBM`, `Invulnerability`, `Veteran`, `IonStorm`, `Gas`, `Tiberium`, `Pod`. The number is normally for the type of the crate, even if the player got something else: `Squad` gives money, and `Unit` can too. `Unit` counts as `Money` if the player already has more than 50 vehicles. `Squad` counts as `Money` if the player already has more than 100 infantry.
