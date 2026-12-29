---
title: Network synchronization
summary: How the computers in a multiplayer match run the same commands on the same frames, compare their results and choose the delay of commands.
category: multiplayer-networking
keys: []
---

Every computer in a multiplayer match calculates the whole match itself. The computers send each other the commands of the players and short reports for comparing the results, but never the state of the game. The match stays in sync as long as every computer starts with the same data, runs the same commands on the same frames in the same order, and calculates the same result from them.

This page is for work on the engine and on programs that analyze its network traffic. How a packet is sent and repeated is on [Network transport timing](/systems/network-transport-timing/), and the checks for received packets are on [Network packet validation](/systems/network-packet-validation/). What the players see is on [Connection problems](/systems/reconnect-dialog/).

Most of the code is in `code/queue.cpp` (frames, waiting, checksums), `code/nettiming.cpp` (timing rules), `code/session.cpp` (master, removal of players), and `code/event.h`, `code/_event.cpp` and `code/event.cpp` (commands).

## Commands and frames

A command is an `EventClass`, such as an order to a unit or the start of production. A new command doesn't change anything yet. It waits in `OutList` until the computer sends its next packet, and gets the frame on which all computers run it, including the sender's own:

```text
frame of the command = (current frame + look-ahead),
                       rounded up to a multiple of the send period
```

Two synchronized values control this:

| Value | Variable | Meaning |
| --- | --- | --- |
| Send period | `Session.FrameSendRate` | Number of frames from one sending of commands to the next |
| Look-ahead | `Session.MaxAhead` | The number of frames between sending a command and running it, before rounding |

They are written as send period/look-ahead: a match starts with `2/6`. [Timing](/systems/network-synchronization/#timing) explains how they change.

Frames that are a multiple of the send period are send frames. On each of them, a computer sends at least one packet to every other player, even without commands. Each packet starts with a [frame report](/systems/network-synchronization/#frame-report). If the commands don't fit into one packet, the computer sends more packets on the same frame, each with its own frame report. On all other frames, it sends no new command packets, waits for nobody and runs no commands. It only repeats packets and acknowledges received ones.

On a send frame, the computer first sends, then [waits](/systems/network-synchronization/#waiting-for-players) if necessary, then compares the [checksums](/systems/network-synchronization/#checksums), and then runs all commands that are due. On frame 0, it waits for the [start check](/systems/network-synchronization/#start-and-load) first and then only sends.

### Order of commands

All commands of a frame run in the order of the houses in `Houses`, and those of one house in the order in which they were given. The list of houses is the same on every computer, with the human players first, so it doesn't matter whose packet arrived first. In LAN games, the human players are sorted by color.

A command is due when its frame is the current one or an earlier one. This can happen after the send period has changed, when its frame is no longer a send frame. The command then runs on the next send frame, on every computer.

There are three exceptions:

- `EXIT`, `OPTIONS` and `PAGEUSER` only run on the computer of the player who gave them. The others close their connection to the player when they get an `EXIT`.
- Commands of a house that is no longer controlled by a human are thrown away.
- A command, but not a frame report, that arrives after its frame has been processed [ends the match](/systems/network-synchronization/#end-of-a-match) for the computer that receives it.

## Waiting for players

On a send frame, a computer only goes on if both of these are true:

- The current frame is less than the lowest of the other players' latest reported frame numbers plus the look-ahead.
- From every other player, it has received at least as many commands as this player's latest frame reports say were sent.

The second rule detects a lost packet with commands. Frame reports without commands can overtake it, so the frame alone wouldn't show that something is missing. The count in the frame report has only 16 bits. After 65,535 commands from one player, this rule no longer detects missing ones. An order to 100 units is 100 commands.

If only one player is left, the computer always goes on.

While it waits, the computer sends a `FRAMESYNC` about every second (960 ms), so that two computers that missed each other's packets don't wait forever. The [window for connection problems](/systems/reconnect-dialog/#waiting-for-a-player) opens after 6.7 seconds or three times the average response time of the slowest connection, whichever is longer. It doesn't open if the timeout runs out first.

When the reconnect timeout runs out, which is 38.4 seconds unless the [launch file](/formats/spawn-ini/#timeouts) changes it, the computer closes one connection: the one whose reported frame is the oldest, even if it was waiting for a command of somebody else. Then the time starts again. The player is [removed from the match](/systems/network-synchronization/#removing-a-player) later, on the same frame for everyone.

### Start and load

On frame 0, and again after a multiplayer save is loaded, every computer forgets what it knows about the others, sends a `FRAMESYNC` and waits until it has heard from each of them. Here the `FRAMESYNC` is repeated every second too. The window opens after 14.4 seconds. If the reconnect timeout runs out, nobody is removed, and the match ends. The players can still [vote somebody out](/systems/reconnect-dialog/#voting-a-player-out) before that.

A `FRAMESYNC` contains a checksum of the data that the sender has started with, `ScenarioCRC`. If it isn't the same as the receiver's own, the match ends for the receiver. The comparison happens with every `FRAMESYNC` during the match, not only at the start. An ordinary frame report also ends the wait for a player, and it doesn't contain this checksum.

| Start | What `ScenarioCRC` contains |
| --- | --- |
| New match | The hash from `StateHash::Take_Start`, with the scenario, the rules, all types, units and buildings, and the cells. [Out-of-sync reports](/using/out-of-sync-reports/#different-files) lists its parts |
| Loaded save | The [checksum](/systems/network-synchronization/#checksums) of the loaded game. It detects most different saves, but not a difference in something that the checksum leaves out |
| Loaded save that was made because of a lost connection | `0` on every computer, so nothing is compared |

When everyone is there, the [measurements of all connections](/systems/network-transport-timing/#round-trip) start again, so that the time for loading doesn't count.

### End of a match

These are the ways in which the synchronization itself ends a match. Each of them only ends it on the computer that notices it:

| Message | Cause |
| --- | --- |
| `Other system not responding!` | A player didn't answer at the start or after a load before the reconnect timeout |
| `Scenarios don't match.` | A `FRAMESYNC` had a different checksum |
| `Packet received too late!` | A command arrived after its frame had been processed. The result of the match is "out of sync" |

A different game checksum doesn't end the match immediately. It stops, and the players [decide how to go on](/systems/reconnect-dialog/#out-of-sync-games).

After a normal end, a computer waits until all others are at most one send period behind, but no longer than 9.6 seconds. In this time, it sends a `FRAMESYNC` every 240 ms, not only on send frames, and ignores a different `ScenarioCRC`. When the others have caught up, it sends four more.

## Checksums

Each computer calculates a checksum of its game on every frame, `GameCRC`, and keeps those of the last 256 frames. A frame report contains the checksum of the frame on which it was sent. The receiver compares it with its own checksum of the frame `Frame` − `Delay`, which is normally [the same one](/systems/network-synchronization/#frame-report), and does this on the frame for which the report is scheduled. So a difference is noticed about one look-ahead later.

The comparison happens before any command of the frame runs, and it finds all players with a different checksum together. Each player is reported once per match. The result only says that two computers are different, not which of them is wrong. If one of three computers has a different game, that one reports both others.

Nothing is compared:

- in the first 256 frames of a match. After a load, the pause is as long as the frame number of the save plus 256 frames, so a save from frame 20,000 is followed by 20,256 frames without a comparison. A difference from this time is found afterward if it still exists
- if the frame of the report was skipped because the send period changed
- for players who have already been reported, and for houses that are no longer controlled by a human

`Compute_Game_CRC` in `code/queue.cpp` adds these values, in this order:

| Part | Values |
| --- | --- |
| Infantry | Position and facing |
| Vehicles | Position, facing of the body and of the turret |
| Buildings | Position and facing |
| Every layer of the map | Position and type of class (`RTTI`) of everything in it |
| `Logic` list | Position and type of class of everything in it |
| Synchronized random generator | Its position, and the next value, without drawing it |

For each object, its values are added together. Then the running 32-bit sum is rotated left by one bit, and the result for the object is added to it. The two values of the random generator are added separately in the same way. The sum starts at 0 on every frame. Positions and facings become numbers like this, with integer division:

```text
position = X / 10 + (Y / 10) × 65536
facing   = ((raw / 128 + 1) / 2) mod 256
```

X and Y are in leptons, and `raw` is the facing as a number from 0 to 65,535. The height isn't used.

Health, credits, missions, targets, power and production aren't part of it. A difference in one of them is only noticed when it changes a position, a facing, the number or order of the things on the map, or the use of random numbers.

`-DESYNCTEST=<frame>` changes the checksum of one computer on purpose. [Desync test](/using/command-line/#desync-test) says which frames work.

## Timing

Each step of the timing has a send period and a look-ahead. A slow connection needs a longer look-ahead, or commands would arrive too late. One player, the [master](/systems/network-synchronization/#the-master), chooses the step from the reports of all players and sends it as a `TIMING` command. So it changes on every computer on the same frame.

### Steps

| Step | Send period/look-ahead | Longest one-way time | Quality |
| --- | --- | --- | --- |
| 1 | `1/4` | 3 frames | Fast |
| 2 | `2/6` | 4 frames | Fast |
| 3 | `3/9` | 6 frames | Normal |
| 4 | `4/12` | 8 frames | Normal |
| 5 | `5/15` | 10 frames | Normal |
| 6 | `6/18` | 12 frames | Poor |
| 7 | `7/21` | 14 frames | Poor |
| 8 | `8/24` | 16 frames | Poor |
| 9 | `9/27` | 18 frames | Bad |
| 10 | `10/30` | 20 frames | Bad |
| 10 with a longer look-ahead | `10/40` to `10/250` | look-ahead − 10 frames | Bad |

The one-way time is half of the worst round trip that any player has reported:

```text
one-way frames = round trip in ms × frame rate / 2000, rounded up
```

The frame rate is the one that the master chooses [at the same time](/systems/network-synchronization/#frame-rate). The needed step is the lowest one whose look-ahead is at least the one-way frames plus the send period. Above 20 frames, the send period is 10, and the look-ahead is the one-way frames plus 10, rounded up to a multiple of 10. The highest value is 250, even if the connection is slower.

For some decisions, the master calculates with a reserve: the round trip × 5 / 4, rounded up.

### Player reports

Each player creates a `NETWORK_REPORT` command 32, 64 and 128 frames after the start, and then every 128 frames. It is sent with the next frame report. All frame numbers in this section and the next count from the start of the match, or from the frame of the save after a load. If no frame has been timed since the last report, the report is skipped.

| Field | Type | Meaning |
| --- | --- | --- |
| `AverageProcessMilliseconds` | u16, 0–1000 | Average time to calculate a frame since the last report. A single frame counts as at most 1000 ms |
| `WorstRoundTripMilliseconds` | u16 | Longest smoothed round trip to another player. `65535` means that at least one connection has no [clean measurement](/systems/network-transport-timing/#round-trip) yet, or a round trip this long |
| `StallMilliseconds` | u16 | Longest single wait for other players in the last two report intervals, at most 65535 |

The reports are commands, so every computer has the same ones. A report is out of date 512 frames after the frame it was scheduled for. When a player is removed, their report is deleted.

### Evaluation

The master evaluates the reports at frame 64, at frame 128, and then on every multiple of 256.

**First choice:** if every player has a current report with a round trip at frame 64, the master immediately chooses the step with reserve, whether it is higher or lower than `2/6`. The evaluation at frame 128 is then skipped. Otherwise it tries again at frame 128, and chooses `3/9` if a report or a round trip is still missing.

**Later evaluations** compare the needed step with the current target:

- **Slower:** if the needed step without reserve is higher, or needs a longer look-ahead on step 10, the master changes to it immediately.
- **Faster:** an evaluation counts as good if all of these are true:
  - a lower step is enough, or a shorter look-ahead on step 10, both without and with reserve
  - the longest reported wait is below 100 ms
  - the last change was at least 256 frames ago, or there was none yet, or the timing is already on its way down

  After three good evaluations in a row, the timing goes down by one step, and then by one more step with every further good evaluation. If step 10 is still needed, the look-ahead goes directly to the needed value instead.

Any other evaluation, a change to a slower timing, or a missing report resets the count to 0 and stops the decrease in timing steps.

**Missing reports:** a player who hasn't reported any round trip in the first 512 frames causes `10/250`. If a player has reported one before, but the latest report is out of date or has no round trip, the timing can't get faster. It can still get slower because of the reports of others.

The master only sends a `TIMING` command after an evaluation, and only if the send period, the look-ahead or the frame rate has changed.

### Applying a timing

A `TIMING` command contains the new target. What happens on the frame on which it runs depends on the two values:

| Change | Result |
| --- | --- |
| Neither value gets smaller | Both apply immediately |
| Longer send period, shorter look-ahead | The send period applies immediately. The look-ahead is first the old one, rounded up to the new send period. Beginning with the second send frame after that, it gets shorter by one send period per send frame until it is at the target. If the rounded value would be above 250, the next row applies instead |
| Any other change with a smaller value | The change waits until all commands that were scheduled with the old look-ahead are due |

A change that waits begins on the first frame that is a multiple of both the old and the new send period, and at least the old look-ahead after the frame of the command. On this frame, the new send period applies. The look-ahead becomes the old one minus the old send period, but not less than the target, rounded up to the new send period. On each following send frame, it gets shorter by one send period until it is at the target.

Two examples for a `TIMING` command:

| Change | Steps |
| --- | --- |
| `3/9` to `2/6` at frame 1002 | `2/6` from frame 1014, the first multiple of 3 and 2 from 1011 on |
| `10/60` to `10/30` at frame 2000 | `10/50` from frame 2060, `10/40` from 2070, `10/30` from 2080 |

If a new target arrives while an earlier change isn't finished, it replaces the old target, and is calculated from the values at this moment. If the target is the same, only the frame rate changes.

When a change applies immediately and one of the values gets larger, commands that were sent with the old look-ahead could arrive too late. So every computer moves them. Commands that are scheduled after the frame of the `TIMING` command, but before this frame plus the new look-ahead, rounded up to the new send period, run on that later frame instead. This also applies to commands that arrive afterward, until the next `TIMING` command runs. Frame reports aren't moved.

### Frame rate

The frame rate of a match is synchronized too. It starts at 30, and the `TIMING` command sets it:

```text
frame rate = the lower one of
             the rate of the game speed, and
             1000 / longest AverageProcessMilliseconds, rounded down, at least 1
```

| `GameSpeed` | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Frames per second | 60 | 45 | 30 | 20 | 15 | 12 | 10 |

These rates are only for network games. A longest process time of 0 ms doesn't limit the frame rate. While the report of a player is missing or out of date, the frame rate doesn't change. Each computer waits a whole number of milliseconds per frame, sometimes one more, so that the average is exact.

When a player changes the game speed, the frame rate normally follows with the next evaluation, up to 256 frames later. It changes on the frame on which the `TIMING` command runs. If the change of the timing has to wait, the frame rate waits with it.

### Connection quality

The quality in the table of [steps](/systems/network-synchronization/#steps) is what the players see. If a `TIMING` command has a target with a different quality than the target before, all players get the message `Connection quality target: <quality>.`, even if the change itself applies later. The [diplomacy panel](/systems/chat/#diplomacy-panel) shows the quality of the current values instead. It can say `Bad` for a short time while a long look-ahead gets shorter, because every look-ahead above that of its step counts as `Bad`.

## The master

One player is the master. This player's computer chooses the timing, and the player decides for everyone after a desync and about loading a multiplayer save. Observers and defeated players who are still connected can be the master too.

| Moment | Who becomes the master |
| --- | --- |
| Start of a match | Normally the human player with the lowest house number |
| Load of a multiplayer save in a match started by a client | The player who has [announced themselves as host](/formats/spawn-ini/#the-host), if still in the match, otherwise the human player with the lowest house number |
| Load in a LAN game | The human player with the lowest house number |
| The master is removed | The human player with the lowest house number of those who are left |

The host of a match started by a client announces itself only after the computers have created their connections, which is when they set the master. So the announcement normally has no effect before a load. But a computer that creates its connections later than the host can receive the announcement first, and then has the host as its master. The computers then don't agree on the master, so they can apply different timings or none. To avoid this, a client should give the host the lowest house number. Then both rules choose the same player. In `spawn.ini`, this is the human player with the lowest `Color`, and in a [launch request](/formats/launch-request/) the first human in the list of players.

A lost connection to the master doesn't change who it is. The computers only change it on the frame on which they [remove the player](/systems/network-synchronization/#removing-a-player), so that all of them do it together. The new master keeps the current target and starts all counts again. It doesn't evaluate any reports until the first multiple of 256 that is at least 256 frames later, so it doesn't choose another timing in this time. A change that has already begun is still finished.

## Removing a player

A computer that loses its connection to a player stops waiting for them immediately. The house of the player still exists and does nothing. Multiplayer saves are turned off on this computer. The computer also sends a `REMOVEPLAYER` command with the number of the house.

Every computer counts these commands. The player is removed on the frame on which the commands of more than half of the other human players in the match have run. Observers and defeated players count, and players who have already been removed don't. If two players are left, one report is enough. A removal can immediately cause another one, because fewer players are left.

If the AI takes over the base while a computer is still connected to the removed player, this computer can wait for the player without end. This can happen if not everyone has lost the connection.

On this frame, every computer does the same:

1. It turns off multiplayer saves until a save of the match is loaded.
2. It deletes the timing report of the player, and chooses a new master if necessary.
3. Unless the player was an observer, the AI takes over the base or the player is defeated. In LAN games, the AI takes over. In a match started by a client, `AutoSurrender` in the [launch file](/formats/spawn-ini/#game-options) sets this, and the default is defeat.

The computer of a player who is reported refuses the report of anyone it is [still connected to](/systems/network-packet-validation/#players-and-settings).

## Packet contents

A packet with commands consists of a frame report and any number of commands, without padding, in little-endian byte order. The [transport](/systems/network-transport-timing/#packet-layout) adds its headers in front, and has a complete example.

### Frame report

`FRAMEINFO` and `FRAMESYNC` have the same 17 bytes. A `FRAMESYNC` is always alone in its packet.

| Offset | Field | Type | Meaning |
| --- | --- | --- | --- |
| 0 | `Type` | u8 | `27` (`FRAMEINFO`) or `24` (`FRAMESYNC`) |
| 1 | `Frame` | i32 | Frame on which the commands of the packet run |
| 5 | `IsExecuted` | u8 | Ignored by the receiver |
| 6 | `ID` | i32 | House number of the sender |
| 10 | `CRC` | u32 | `FRAMEINFO`: `GameCRC` of the sender. `FRAMESYNC`: `ScenarioCRC` |
| 14 | `CommandCount` | u16 | Number of commands that the sender has sent in this match, see below |
| 16 | `Delay` | u8 | Look-ahead of the sender |

The receiver calculates the frame of the sender as `Frame` − `Delay`. On a send frame, when the look-ahead is a multiple of the send period, this is the real frame. Otherwise the result can be too high, by at most the send period − 1, because `Frame` is rounded up.

The `CommandCount` of a `FRAMEINFO` doesn't include any commands of the same send frame. If several packets are sent on one frame, all have the same count. A `FRAMESYNC` that is sent while waiting on this frame already includes them. So the loss of one of them is only noticed with the next frame report or `FRAMESYNC`. The count starts at 0 again after a load.

### Commands in a packet

A command is one byte with its number, followed by its data. It has no frame and no sender of its own, because both are in the frame report. Two commands have another layout:

| Command | Layout |
| --- | --- |
| `MEGAMISSION` | Number, count (u8, at least 1), the 28 bytes of the first unit, then 8 bytes for each further unit, which are the unit itself as an object. Units are only grouped if their commands follow each other directly and have the same mission, target and destination. Each unit counts as one command |
| `ADDPLAYER` | Number, size (u32), then this many bytes |

`MEGAMISSION_F` is never grouped.

### Command types

An "object" is a unit, building or other target with 8 bytes, a type (i32) and an ID (i32). The type is `52` (`RTTI_ABSTRACT`) for every unit, building or other object, with the number that the game gave it as the ID. For a cell, the type is `11` (`RTTI_CELL`), and the ID is X + 1000 × Y. Without a target, both are `0`. A "cell" is X and Y as i16 each.

| No. | Name | Bytes | Data |
| --- | --- | --- | --- |
| 0 | `EMPTY` | 0 | |
| 1 | `POWERON` | 8 | object |
| 2 | `POWEROFF` | 8 | object |
| 3 | `ALLY` | 4 | house number i32 |
| 4 | `MEGAMISSION` | 28 | object, mission i32, target object, destination object |
| 5 | `MEGAMISSION_F` | 36 | like `MEGAMISSION`, then speed type i32 and maximum speed i32 |
| 6 | `IDLE` | 8 | object |
| 7 | `SCATTER` | 8 | object |
| 8 | `DESTRUCT` | 0 | |
| 9 | `DEPLOY` | 8 | object |
| 10 | `PLACE` | 9 | type of class i32, cell, production category u8 |
| 11 | `OPTIONS` | 0 | |
| 12 | `GAMESPEED` | 4 | speed i32 |
| 13 | `PRODUCE` | 9 | type of class i32, index in its list i32, production category u8 |
| 14 | `SUSPEND` | 9 | like `PRODUCE` |
| 15 | `ABANDON` | 9 | like `PRODUCE` |
| 16 | `PRIMARY` | 8 | object |
| 17 | `SPECIAL_PLACE` | 8 | index of the superweapon i32, cell |
| 18 | `EXIT` | 0 | |
| 19 | `ANIMATION` | 16 | animation i32, owner i32, X i32, Y i32 |
| 20 | `REPAIR` | 8 | object |
| 21 | `SELL` | 8 | object |
| 22 | `SELLCELL` | 4 | cell |
| 23 | `SPECIAL` | 4 | bit field with special rules |
| 24 | `FRAMESYNC` | 7 | [frame report](/systems/network-synchronization/#frame-report). Its entry in `EventLength` is 0 |
| 25 | `MESSAGE` | 0 | |
| 26 | `RESPONSE_TIME` | 1 | look-ahead u8 |
| 27 | `FRAMEINFO` | 7 | [frame report](/systems/network-synchronization/#frame-report) |
| 28 | `SAVEGAME` | 0 | |
| 29 | `ARCHIVE` | 16 | object, target object |
| 30 | `ADDPLAYER` | 4 + size | size u32, data |
| 31 | `TIMING` | 5 | `DesiredFrameRate` u16, `MaxAhead` u16, `FrameSendRate` u8 |
| 32 | `PROCESS_TIME` | 2 | u16 |
| 33 | `PAGEUSER` | 0 | |
| 34 | `REMOVEPLAYER` | 4 | house number i32 |
| 35 | `LATENCYFUDGE` | 4 | value i32 |
| 36 | `NETWORK_REPORT` | 6 | [three times u16](/systems/network-synchronization/#player-reports) |
| 37 | `ABANDON_COUNT` | 13 | type of class i32, index in its list i32, count i32, production category u8 |
| 38 | `GRANT_CONTROL` | 4 | house number i32 |
| 39 | `CHAT_PROOF` | 16 | reserved |
| 40 | `SELECTED` | 8 | object |
| 41 | `UNDEPLOY` | 8 | object |

The game never creates `EMPTY`, `ANIMATION`, `SPECIAL`, `MESSAGE`, `RESPONSE_TIME`, `ADDPLAYER`, `PROCESS_TIME`, `PAGEUSER`, `LATENCYFUDGE` and `CHAT_PROOF` in a network game. What it does when it receives one:

- `EMPTY`, `ANIMATION`, `SPECIAL` and `PROCESS_TIME` are [refused](/systems/network-packet-validation/#checks-for-all-commands).
- `RESPONSE_TIME` still changes the look-ahead, if the master has sent it and the value is [allowed](/systems/network-packet-validation/#timing).
- `LATENCYFUDGE` stores its value and shows the other players a message that the setting was changed. The timing doesn't use the value.
- The others have no effect on the match.

## Changing the code

### Same results everywhere

Everything that a frame calculates has to be the same on every computer:

- Only use synchronized state. The local player, the selection, the view, the options of the player, the real time, and sounds are different on each computer.
- Change the match only in a command, not directly when the player clicks. Add the command to `OutList`.
- Draw random numbers that change the match from `Scen->RandomNumber`, for example with `Random_Pick` or `Percent_Chance`. For effects that only one player gets, use `Sim_Random_Pick` or `Sim_Percent_Chance`. One additional draw on one computer is enough for a desync.
- When a connection is closed during a match, move the later entries of `TheirFrameSync` up by one, as `Kick_Player_Now` does. The entries have the same index as the connections. Otherwise the next player gets the frame and the command counts of the one who left, and the match can wait for commands that don't exist.

### Adding a command

1. Add the command at the end of `EventType` in `code/event.h`, directly before `LAST_EVENT`. The numbers are sent over the network, so never insert, remove or reorder one.
2. Add its data to the union in `EventClass`, with types of a fixed size and without pointers. It can have up to 36 bytes. `EventClass` has to stay at 46 bytes, because the size of command packets is calculated from it.
3. Add its size to `EventLength` and its name to `EventNames` in `code/_event.cpp`, at the same position. The compiler doesn't notice a missing entry. A missing size counts as 0, so the other players get the command without its data, and the match goes out of sync. A missing name is a null pointer.
4. Add an `Execute_` function and its case in `EventClass::Execute` in `code/event.cpp`.
5. Check everything that comes from the network before using it, above all indexes. If the command is for a unit or building, add it to `EventClass::Subject`, which checks the owner. A new reason for a refusal needs an entry in `RejectReason` and, at the same position, in `RejectReasonNames`. Also add it to `Is_Announced` if an unmodified game can never cause it.
6. Update `tests/netpacket/netcontract.cpp`. It checks the numbers from 35 on, `LAST_EVENT`, the size of `EventClass`, and the data sizes of the production commands and of those from 36 on. It doesn't notice when two commands below 35 are exchanged.
7. Raise the [version](/systems/network-synchronization/#versions).

### Changing the checksums

- **New state in `GameCRC`:** add it in `Compute_Game_CRC`, in an order that is the same on every computer, without drawing a random number. More state means that a desync is noticed earlier.
- **New setting or type that changes the match:** add it to `Compute_CRC` of its class. The start check uses these functions, so players with different values are told at the start instead of going out of sync later.

The test `saveserial` fails after a change to one of these functions, until `tests/saveserial/functions.txt` is updated.

### Versions

Two versions can only play together if they have the same numbers and sizes of commands, the same timing rules, the same checksums, and calculate the same results. The game only checks a part of this:

| Check | When |
| --- | --- |
| [Product ID](/systems/network-transport-timing/#product-id) | On every packet |
| `ScenarioCRC` | At the start and with every `FRAMESYNC` |
| IDs of the rules, art and AI files, build number, range of versions | When a player joins in a LAN lobby. The launch file has no such check, so [the client has to do it](/formats/spawn-ini/#same-settings) |

The first change in a release cycle to the commands, to a packet of the global channel, or to what a network game calculates has to raise the product ID. Later changes in the same cycle raise `GameVersionSerial` in `code/saveload.cpp` instead.

## Debug log

These lines in the [debug log](/using/debug-logging/) show what the synchronization does. The lines for refused packets are on [Network packet validation](/systems/network-packet-validation/#finding-the-reason).

| Line | Meaning |
| --- | --- |
| `Network report at frame <n> from player <house>: process <ms> ms, RTT <ms> ms, longest wait <ms> ms` | A report of a player. An RTT of `-1` means that it isn't measured yet |
| `Network timing evaluation at frame <n>: <a> of <b> reports fresh, worst process <ms> ms, RTT <ms> ms, wait <ms> ms, <fps> fps -> <change to or keep> <send period>/<look-ahead>` | Only on the computer of the master. `(incomplete)` after the RTT means that a round trip is missing, `(never measured)` that a player has had none for 512 frames |
| `Network timing event at frame <n> from player <house>: <send period>/<look-ahead> at <fps> fps <applied or staged>` | A `TIMING` command. `staged` means that the change waits for a later frame |
| `DoList: Moving event from frame <n> to frame <m>` | A command was moved because the look-ahead got longer |
| `Executing REMOVEPLAYER event from player <house> for player <house>. Frame is <n>` | A player has reported a lost connection |
| `Removing player <house> at frame <n>` | Enough players have reported it |
| `Start check failed at frame <n>: connection <house> sent <hash>, this machine has <hash>` | `ScenarioCRC` is different. The [hashes of all parts](/using/out-of-sync-reports/#different-files) follow |
| `Player <name> (house <house>) has gone out of sync on frame <n>` | `GameCRC` is different. The game also writes an [out-of-sync report](/using/out-of-sync-reports/) |

[`-MPDEBUG`](/using/command-line/#multiplayer-debug) shows some of these values on the screen during a match.
