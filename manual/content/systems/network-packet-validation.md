---
title: Network packet validation
summary: Which checks a received packet and its commands have to pass in a multiplayer match, and what the debug log says when one is rejected.
category: multiplayer-networking
keys: []
---

A received packet has to pass several checks before it can change the match. This page lists them from the first to the last, with the reason that the [debug log](/using/debug-logging/) shows for each. It is for work on the engine, a client or a tunnel server. The layout of the bytes is on [Network transport timing](/systems/network-transport-timing/#packet-layout) and [Network synchronization](/systems/network-synchronization/#packet-contents).

## Finding the reason

Look for the beginning of the line in the debug log:

| Line in the log | Checks |
| --- | --- |
| `Network packet drop [<reason>]: <count>` | [Datagram and connection](/systems/network-packet-validation/#datagram-and-connection) |
| `Network event packet drop [<reason>]: <count>` | [Command packets](/systems/network-packet-validation/#command-packets) |
| `Rejected network event: <reason>, type <number>, origin <house>, detail <value> (count <count>)` | [Commands](/systems/network-packet-validation/#checks-for-all-commands). The type is the number in the [list of commands](/systems/network-synchronization/#command-types), and the detail is the value that was rejected, or what it belongs to |
| `In-game global packet drop [<reason>]: <count>` | [Global messages](/systems/network-packet-validation/#global-messages) |

The game counts the rejections for each reason, and only writes a line for the 1st, 2nd, 4th, 8th and so on. So the latest number in the log can be too low. The counts begin when the program starts, with two exceptions: reasons with `connection-` are counted separately for each connection, and those with `udp-` or `transport-` begin again when the network is set up again.

**If there is no line,** the packet may be one of these, which are dropped without one:

- a datagram from a tunnel that is not longer than the 4 bytes of the tunnel header, or is for another tunnel ID
- an empty datagram, or one with more than 2,048 bytes without the tunnel header
- a packet from an [IP address of the computer itself](/systems/network-transport-timing/#sockets-and-addresses)
- a packet with an unknown magic number, including the private packets of a version with another [product ID](/systems/network-transport-timing/#product-id)
- a private packet from an address without a connection
- a global packet with another product ID
- a repeated packet with acknowledgment that [has already arrived](/systems/network-transport-timing/#order-and-duplicates)

Commands to a unit or building that no longer exists are also ignored without a line.

## Datagram and connection

These checks apply to every packet, in this order: tunnel header, size, checksum, own address, magic number, sender, header of the connection.

| Reason | Cause |
| --- | --- |
| `udp-too-short` | 1 to 4 bytes, so there is nothing after the checksum |
| `udp-too-large` | More than 1,536 bytes after the checksum |
| `udp-bad-crc` | The checksum is wrong |
| `manager-short-magic` | Only 1 byte after the checksum |
| `connection-short-header` | A private packet with less than 7 bytes, or a global one with less than 9, without the checksum |
| `connection-invalid-code` | The code isn't 0, 1 or 2 |
| `connection-invalid-length` | An acknowledgment with data |
| `connection-empty-data` | A data packet without data. The sending side also uses this reason if the program tries to send one |
| `connection-oversized-data` | More data than the connection accepts: 506 bytes for a private one, 999 for a global one. Also used on the sending side |

`connection-output-too-small`, `transport-output-too-small`, `transport-send-length` and `transport-send-address` are errors in the local program, such as a buffer that is too small for a received packet, or a packet to send with a wrong size or address. The other computer didn't cause them.

### Sender address

A private packet has to come from the address of a connection. The IP address has to be the same. The port has to be the same too, unless one of the two ports is 0. So a player whose port is stored as 0 can send from any port. The first connection that fits is used. A packet never changes the stored address of a player.

With a tunnel, the address is the IP address 0 and the sender's tunnel ID as the port. The game takes this ID from the packet and doesn't check that the datagram came from the tunnel server.

## Command packets

A command packet is accepted as a whole or not at all. All of it is decoded before the first command is added to the queue.

| Reason | Cause |
| --- | --- |
| `empty packet` | No data |
| `invalid event type` | A command with a number of 42 or higher |
| `invalid packet prefix` | The packet doesn't begin with `FRAMEINFO` or `FRAMESYNC` |
| `truncated packet envelope` | Less than the 17 bytes of the [frame report](/systems/network-synchronization/#frame-report) |
| `sender identity mismatch` | The house number in `ID` doesn't match the house number of the player on this connection |
| `framesync is not alone` | More data after a `FRAMESYNC` |
| `invalid frame arithmetic` | `Frame` is negative, `Delay` is higher than `Frame`, or the frame of the sender (`Frame` − `Delay`) is more than 250 above the receiver's frame |
| `nested packet envelope` | A second `FRAMEINFO` or `FRAMESYNC` in the packet |
| `truncated event` | The data of a command is cut off |
| `zero megamission count` | A `MEGAMISSION` with the count 0 |
| `truncated megamission` | A `MEGAMISSION` with fewer units than its count says, or without a count |
| `truncated add-player data` | An `ADDPLAYER` with less data than its size says, or without a complete size |
| `invalid event length` | The entry in `EventLength` is larger than the data of `EventClass`, or isn't 4 for `ADDPLAYER`. This is a mistake in the program |
| `invalid connection` | The connection was closed while the packet was waiting |

`trailing packet bytes` is also in the code, but can't occur with the protocol that all matches use.

A rejected command packet isn't sent again, because it has already been acknowledged. If it had commands, the receiver normally learns from the next frame report that they are missing, and [waits for them](/systems/network-synchronization/#waiting-for-players) until the reconnect timeout. So a sender that builds wrong packets loses the connection.

These are accepted:

- **Old frame reports:** the highest frame and the highest command count that a player has reported are used, so an older report changes neither.
- **`IsExecuted`:** the game ignores the value in the packet.
- **A command count that is more than 500 higher than before:** the game writes details to the file `badcount.txt` in its current folder, and overwrites an older one.

## Checks for all commands

The commands are checked again on the frame on which they run. Except for [`REMOVEPLAYER`](/systems/network-packet-validation/#players-and-settings), every computer makes the same checks on the same frame with the same result, so the match stays in sync when a command is rejected. A rejected command does nothing, and all other commands of the frame run.

| Reason | Cause |
| --- | --- |
| `invalid type` | The command has the number 0 (`EMPTY`) |
| `invalid origin`, `missing origin` | The house number of the sender is outside the list, or no house has it. This can't come from a packet of another player, because the house was already compared with the connection |
| `event no client sends` | `SPECIAL`, `ANIMATION` or `PROCESS_TIME` in a network game. The game never sends them |
| `unauthorized subject` | In a network game, the sender isn't allowed to command this unit or building |

`EXIT`, `OPTIONS` and `PAGEUSER` of other players don't run on this computer, so they don't get to these checks.

### Owner

For `unauthorized subject`, the owner at the moment when the command runs matters. So orders that a player gave to a building just before it was captured are rejected.

| Allowed for | Commands |
| --- | --- |
| Only the owner | `POWERON`, `POWEROFF`, `REPAIR`, `PRIMARY`, `SELL`, `SELECTED` |
| The owner, and allies with [shared control](/systems/chat/#shared-control) from the owner | `IDLE`, `DEPLOY`, `SCATTER`, `UNDEPLOY`, `ARCHIVE`, `MEGAMISSION`, `MEGAMISSION_F` |

Shared control only counts while the match allows it, the two players are allied with each other, and the ally is neither defeated nor an observer.

If the unit or building no longer exists, is inactive or has no health left, the command is ignored without a line in the log.

## Rules for each command

"Network" means that the rule only applies in network games. "Message" means that all players see [who sent the command](/systems/network-packet-validation/#message-to-all-players).

### Production and placement

| Command | Rejected if | Reason | Network | Message |
| --- | --- | --- | --- | --- |
| `PRODUCE`, `ABANDON`, `ABANDON_COUNT` | The type doesn't exist. For the two `ABANDON` commands, the index `-1` is allowed and means what the factory is building | `invalid production selector` | no | yes |
| `PRODUCE`, `SUSPEND`, `ABANDON`, `ABANDON_COUNT` | The [production category](/systems/production/#production-categories) doesn't exist, or is wrong for the type | `invalid production category` | no | yes |
| `PRODUCE` | The sender can't build the type at this moment. Resuming a paused unit or building of the same type is always allowed | `production without its requirements` | yes | no |
| `ABANDON_COUNT` | The count is below 1 or above [`MaximumQueuedObjects`](/keys/maximumqueuedobjects/) + 1 | `invalid abandon count` | no | yes |
| `PLACE` | The production category doesn't exist | `invalid production category` | no | yes |
| `PLACE` | What is finished isn't a building | `placement of a non-building` | yes | yes |
| `PLACE` | The cell isn't on the playable map | `placement off the map` | yes | yes |
| `PLACE` | The place is too far from the [base](/systems/base-adjacency/), and the building isn't an upgrade for the building there. Walls can also be next to a cell that belongs to the sender, such as one with their own wall | `placement away from the base` | yes | no |
| `PLACE` | A cell of the foundation is under the sender's shroud. Buildings with `ToTile` are allowed | `placement under the shroud` | yes | no |

With the cell (0, 0) or (−1, −1), `PLACE` means that the unit leaves through its factory, so only the category is checked. If nothing is finished, `PLACE` does nothing and isn't rejected.

### Units and buildings

| Command | Rejected if | Reason | Network | Message |
| --- | --- | --- | --- | --- |
| `MEGAMISSION`, `MEGAMISSION_F` | The number is neither a mission nor the one for no mission | `invalid mission` | no | yes |
| `MEGAMISSION`, `MEGAMISSION_F` | A player can't give this mission. Allowed are none, attack, move, queued move, guard, area guard, enter, capture, sabotage, harvest, patrol and unload | `mission no player order gives` | yes | yes |
| `MEGAMISSION`, `MEGAMISSION_F` | The target or destination is a unit or building under the sender's shroud. Own and allied ones are allowed | `order against a hidden object` | yes | no |
| `POWERON`, `POWEROFF` | The building doesn't have [`TogglePower=yes`](/keys/togglepower/), has neither a `Drain` above 0 nor `Powered=yes`, can't be selected, or counts as a deployed vehicle | `power toggle the power cursor refuses` | yes | yes |
| `REPAIR` | It isn't a building, or it can't be repaired. A building can be repaired if it is damaged and has [`Repairable=yes`](/keys/repairable/), or has a limpet drone on it, but not if it counts as a deployed vehicle. Stopping a repair is always allowed | `repair the repair cursor refuses` | yes | no |
| `SELL` | It [can't be sold](/systems/network-packet-validation/#selling) | `sale the sell cursor refuses` | yes | no |
| `SELLCELL` | The cell isn't on the playable map, or has a wall that doesn't belong to the sender or is under the sender's shroud | `sale of a wall the sender does not own` | yes | yes |
| `UNDEPLOY` | The building has no [`UndeploysInto`](/keys/undeploysinto/), or is a construction yard in a match without MCV redeployment | `building is not allowed to undeploy` | yes | no |

`POWERON` and `POWEROFF` for a firestorm wall do nothing and aren't rejected. The same goes for `SELLCELL` on a cell of the map without a wall.

### Selling

`SELL` is allowed for:

- a building with a buildup animation that isn't being built or sold
- a firestorm wall while its firestorm is off, in any state
- a vehicle or aircraft that is in contact with a building with [`UnitRepair=yes`](/keys/unitrepair/) and less than half a cell away from it

Buildings with [`Unsellable=yes`](/keys/unsellable/), buildings that count as a deployed vehicle, and infantry can never be sold.

### Players and settings

| Command | Rejected if | Reason | Network | Message |
| --- | --- | --- | --- | --- |
| `SPECIAL_PLACE` | The index isn't a superweapon of the sender | `invalid super weapon` | no | yes |
| `SPECIAL_PLACE` | The superweapon has [`Action=EMPulse`](/keys/action/#scope-superweapontype), and the target isn't in range of the cannon that would fire, which is the sender's working cannon nearest to the target. With `EMPulseRange`, the range isn't checked. Without a cannon that can fire, the command does nothing and isn't rejected | `superweapon target out of range` | yes | no |
| `ALLY` | The house doesn't exist | `invalid ally house` | no | yes |
| `ALLY` | Alliances are off or fixed, the sender is defeated, or the other player isn't human or is the sender | `alliance the match does not allow` | yes | yes |
| `GRANT_CONTROL` | The house doesn't exist | `invalid grant house` | no | yes |
| `GRANT_CONTROL` | The conditions for [shared control](/systems/chat/#shared-control) aren't met. It is always rejected outside network games | `control grant the match does not allow` | no | no |
| `GAMESPEED` | The value isn't 0 to 6. Any player can send it | `invalid game speed` | no | yes |
| `LATENCYFUDGE` | The value isn't 0 to 3. Any player can send it, but the game never does | `invalid latency fudge` | no | yes |
| `REMOVEPLAYER` | The house doesn't exist | `invalid removed house` | no | yes |
| `REMOVEPLAYER` | The reported player is the one on this computer, and the connection to the sender still exists | `removal of a connected player` | yes | no |

A `REMOVEPLAYER` for the AI, the sender or a player who has already been removed is ignored without a line in the log. See [Removing a player](/systems/network-synchronization/#removing-a-player) for when this happens. `SAVEGAME` has no rule, so any player can send it.

`invalid animation type` and `invalid animation owner` belong to `ANIMATION`, which is always rejected in network games before they are checked.

### Timing

| Command | Rejected if | Reason |
| --- | --- | --- |
| `TIMING`, `RESPONSE_TIME` | The sender isn't the [master](/systems/network-synchronization/#the-master) on the frame on which the command runs | `unauthorized timing` |
| `TIMING` | A value is outside its limits | `invalid timing values` |
| `RESPONSE_TIME` | The look-ahead is outside the range of 2 to 250 frames, isn't a multiple of the current send period, or is shorter than two send periods | `invalid timing values` |
| `TIMING` | The frame is negative or, if a value increases, too close to 2,147,483,647: there have to be at least 250 frames left | `invalid timing arithmetic` |
| `TIMING` | The current values don't allow a change. This doesn't happen in an ordinary match | `unschedulable timing` |
| `NETWORK_REPORT` | The process time is above 1000 ms, or the sender isn't in the list of players for the timing. The list has at most 8 | `invalid network report` |

These rejections don't cause a message to the players. The limits for `TIMING` are:

| Value | Limit |
| --- | --- |
| Frame rate | 1 to 60 |
| Send period | 1 to 10 |
| Look-ahead | A multiple of the send period, at least 3 send periods (at least 4 frames if the send period is 1), at most 250 |

An accepted `RESPONSE_TIME` cancels a [change of the timing](/systems/network-synchronization/#applying-a-timing) that is still waiting.

### Message to all players

For the reasons with "yes" under "Message", and for `event no client sends`, every player in a network game sees `<player> sent an illegal command.` An unmodified game of the same version normally doesn't cause them. The message appears once per player and reason in a match, and nobody is removed.

The other reasons can also happen to an honest player, because the match can change between the click and the frame on which the command runs. For example, the building next to a planned one is destroyed, or a target drives into the shroud.

## Global messages

Chat, loading progress, votes and similar messages use the [global channel](/systems/network-transport-timing/#global-channel) and aren't commands. During a match, a global packet needs the [product ID](/systems/network-transport-timing/#product-id) of this version and 999 bytes of data.

| Sender | Messages |
| --- | --- |
| Anybody | `NET_QUERY_GAME`, `NET_QUERY_PLAYER` |
| Only players in the match | `NET_SIGN_OFF`, `NET_MESSAGE`, `NET_PROGRESS_REPORT`, `NET_READY_TO_GO`, `NET_PROPOSE_KICK`, `NET_MOVIE_SKIP`, `NET_HOST_ANNOUNCE`, `NET_DESYNC_HEARTBEAT` |
| Only the [host](/systems/network-synchronization/#the-host) | `NET_DESYNC_CONTINUE`, `NET_LOAD_GAME` |

All others are rejected as `invalid command`. `NET_READY_TO_GO` is accepted, but does nothing during a match.

The game finds the sender by the address. First it looks for players with the same IP address and port. If there are none, it looks for players with the same IP address whose stored port is 0. If two players fit in the same step, the message is rejected. This is stricter than for a [private packet](/systems/network-packet-validation/#sender-address), where port 0 fits immediately and the first connection is used. A name in the message isn't used to find the sender.

| Reason | Messages | Cause |
| --- | --- | --- |
| `invalid length` | All | Not 999 bytes |
| `invalid command` | All | Not one of the messages above |
| `sender is not a session member` | All except the two queries | The address doesn't belong to a player |
| `ambiguous session-member endpoint` | All except the two queries | The address fits two players |
| `unterminated player name` | `NET_QUERY_PLAYER`, `NET_MESSAGE` | None of the 64 bytes of the name is zero |
| `unterminated message` | `NET_MESSAGE` | None of the 224 bytes of the text is zero |
| `invalid session-member color` | `NET_MESSAGE` | The color that this computer has stored for the player isn't in the list of colors |
| `invalid progress value` | `NET_PROGRESS_REPORT` | Not 0 to 100 |
| `invalid kick player` | `NET_PROPOSE_KICK` | The vote isn't against a player in the match |
| `self kick proposal` | `NET_PROPOSE_KICK` | The vote is against the sender |
| `duplicate kick proposal` | `NET_PROPOSE_KICK` | The sender has already voted against this player |
| `kick proposal queue full` | `NET_PROPOSE_KICK` | 64 votes are waiting |
| `sender is not the master` | `NET_DESYNC_CONTINUE`, `NET_LOAD_GAME` | Another player is the host, and the out-of-sync window isn't open |
| `invalid saved game slot` | `NET_LOAD_GAME` | The number isn't 0 to 999 |

Some accepted messages are still ignored:

- `NET_HOST_ANNOUNCE`, if another player has already been announced as host. The log says `Ignoring a host announcement from <player> while <player> is master`.
- `NET_LOAD_GAME`, while another load is waiting. The message only contains the number of a [numbered save](/formats/save-games/#numbered-multiplayer-saves), so it can't load any other file.
- `NET_MOVIE_SKIP`, if it isn't for the movie that this computer is waiting for.

The `KickerID` in a vote isn't used. The vote belongs to the player with the address of the sender.

## Limits of the checks

These checks find damaged packets, drop most packets from unknown addresses, and reject commands that the rules of the match don't allow. They don't detect every changed program:

- The checksum of a packet isn't a signature, because every program can calculate it.
- Players are only recognized by their address or tunnel ID. Packets are neither encrypted nor authenticated.
- Every computer has the complete state of the match. So the checks can't prevent a changed program from showing its player what is under the shroud.
- In a match of two players, a forged `REMOVEPLAYER` isn't executed on the computer of the reported player, but on the other one. The match then goes out of sync. With more players, more than half of the others have to report somebody.
