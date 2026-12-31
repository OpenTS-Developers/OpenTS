---
title: Network transport timing
summary: How the game builds, sends and resends packets in a multiplayer match, when it stops trying, and what the packet layouts, sizes and timeouts are.
category: multiplayer-networking
keys: []
---

All network traffic of a match is UDP over IPv4. This page is about how the game packs its data into datagrams, and when it sends a packet again. It is for work on the engine, a client or a tunnel server. The commands inside the packets are on [Network synchronization](/systems/network-synchronization/#packet-contents), and the reasons why a packet is dropped on [Network packet validation](/systems/network-packet-validation/).

There are two ways to send something:

| | Private connection | Global channel |
| --- | --- | --- |
| Used for | Commands and frame reports | Lobby, chat, loading progress, votes and everything else |
| Number | One for each other player | One for everybody |
| Time until a repeat | Measured for each connection | Fixed |
| Packet that is never acknowledged | Is repeated until the connection is closed | Is thrown away after the timeout |

The code is in `code/wspudp.cpp` (datagrams and tunnel), `code/ipxmgr.cpp` (connections), `code/connect.cpp` and `code/ipxgconn.cpp` (order and repeats), and `code/nettiming.cpp` (measuring and timeouts).

## Packet layout

A datagram consists of these parts, in this order and without padding:

| Part | Size | Content |
| --- | --- | --- |
| Tunnel header, only with a tunnel | 4 | ID of the sender and ID of the recipient, u16 each, in network byte order (big-endian) |
| Checksum | 4 | u32, calculated from everything after it |
| Magic number | 2 | u16, `0x4F03` for a private packet, `0x1235` for a global one |
| Code | 1 | `0`: data that has to be acknowledged. `1`: data without acknowledgment. `2`: acknowledgment |
| Packet number | 4 | u32. An acknowledgment has the number of the packet that arrived |
| Product ID, only in a global packet | 2 | u16, `0x4F03` |
| Data | | Not in an acknowledgment |

Except for the tunnel header, all numbers are little-endian. The magic number of a private packet is the [product ID](/systems/network-transport-timing/#product-id), so it changes with it.

For the checksum, begin with 0. Take 4 bytes at a time as a little-endian u32, rotate the sum left by one bit, and add the value, all with 32 bits. If 1 to 3 bytes are left at the end, fill them up with zeros to 4. The tunnel header isn't part of the checksum.

### Example

This datagram, without a tunnel, contains a frame report and the command to set the game speed to 2. The sender is the player with house 1 on frame 100, with the timing `2/6`, and has sent 3 commands before:

```text
2A 6F DB FA   checksum 0xFADB6F2A
03 4F         magic number, private packet
00            code: has to be acknowledged
05 00 00 00   packet number 5
1B            FRAMEINFO (27)
6A 00 00 00   Frame: 106
00            IsExecuted
01 00 00 00   ID: house 1
78 56 34 12   CRC, here 0x12345678
03 00         CommandCount: 3
06            Delay: look-ahead of 6
0C            GAMESPEED (12)
02 00 00 00   game speed 2
```

The receiver answers with this acknowledgment:

```text
06 9E 04 0A   checksum 0x0A049E06
03 4F         magic number
02            code: acknowledgment
05 00 00 00   number of the packet that arrived
```

This Python function calculates the checksum:

```python
def checksum(data):
    total = 0
    data += bytes(-len(data) % 4)
    for i in range(0, len(data), 4):
        value = int.from_bytes(data[i:i + 4], "little")
        total = ((total << 1) + (total >> 31) + value) & 0xFFFFFFFF
    return total
```

## Sizes and queues

| Limit | Value |
| --- | --- |
| Data in a private packet | 506 bytes, so 517 with header and checksum |
| Data in a global packet | 999 bytes during a match, so 1,012 with header and checksum |
| Largest datagram that the game accepts | 1,536 bytes after the checksum |
| Private packets waiting, for each connection | 32 to send, 32 received |
| Global packets waiting | 160 to send, 320 received |
| Datagrams that the game takes from the socket at once | 128. The rest wait in Windows until the next time |
| Command packets that a waiting game processes at once | 64. The rest wait for the next pass |
| Socket buffers | 128 KiB each for sending and receiving, if the system allows it |

The 506 bytes are 11 times the size of `EventClass` (46 bytes). The build stops with an error if a global packet with header, checksum, tunnel header and the 8 bytes of a CnCNet V3 bridge would be larger than 1,024 bytes.

**Full send queue:** if even one connection's queue is full, a command packet for all players is sent to nobody. The sender still runs its commands and counts them, so the others wait for them until the [reconnect timeout](/systems/network-synchronization/#waiting-for-players). Code that sends packets has to stay far below the limit of 32 unacknowledged ones. The log says `Send overflow <count>` only for the global channel.

**Full receive queue:** a packet that doesn't fit isn't acknowledged. If it has to be acknowledged, the sender repeats it. Otherwise it is lost. The last free place of a private connection is only used for the next expected packet with acknowledgment. For a private packet, the log says `Recive buffer overflow <count>`, spelled like this, and the packets behind it wait for the next pass. For a global packet with acknowledgment, it says `Failed to queue incoming packet. Ack not sent`.

## Order and duplicates

On a private connection, packets with and without acknowledgment are numbered separately, both from 0. All global packets have one common count.

| Packet | Repeated | Order | Duplicates |
| --- | --- | --- | --- |
| Private, with acknowledgment | Until acknowledged | In the order of the numbers. After a gap, later packets wait | Acknowledged again and thrown away |
| Private, without | Never, so it can get lost | As it arrives. It can overtake packets of both types | Not detected |
| Global, with acknowledgment | Until acknowledged or timed out | As it arrives | Detected by address and number among the last 320 packets of this kind, acknowledged again and thrown away |
| Global, without | Never, so it can get lost | As it arrives | Not detected |

A packet is acknowledged when it is put into the receive queue, before its content is checked. So a packet that is [rejected](/systems/network-packet-validation/#command-packets) because of its commands isn't sent again.

Command packets have to be acknowledged if they contain commands. A `FRAMESYNC` never has to. A frame report without commands only has to for [measuring](/systems/network-transport-timing/#packets-for-measuring).

## Round trip

Each private connection measures its round trip, which is the time from sending a packet until its acknowledgment. This includes the time until the game looks for new packets again. Only a packet that was sent once gives a clean measurement. After a repeat, nobody knows which copy was acknowledged.

The first clean measurement R sets the smoothed round trip S and its variation D, in whole milliseconds. All divisions are rounded down:

```text
S = R
D = (R + 1) / 2
```

Each later one changes both. D uses the S from before:

```text
D = (3 × D + |S − R| + 2) / 4
S = (7 × S + R + 4) / 8
```

A connection without any value also takes the first acknowledgment of a repeated packet, counted from when the packet was first sent. This provisional value is too high rather than too low. It is only used for repeating packets and for the connection timeout, and the connection still counts as unmeasured in the [reports to the master](/systems/network-synchronization/#player-reports). The first clean measurement replaces it completely.

All measurements start again when everyone is ready at the start of a match or after a load, so that the time for loading doesn't count.

### Packets for measuring

If a player gives no commands, none of their packets would need an acknowledgment. So a frame report without commands asks for one if both of these are true:

- At least one connection has no clean measurement.
- At least 32 frames have passed since the last packet that asked for one.

The first frame report after the `FRAMESYNC` packets of the start asks for one too. The game only checks this on send frames, so it can take a few frames longer than 32. When all connections are measured, frame reports no longer ask. New measurements then come from packets with commands. There is normally at least one about every 128 frames, because the reports to the master are commands.

If only one player is left, no more packets are sent for measuring.

## Repeats

The retry timeout of a connection is calculated after each measurement:

```text
retry timeout = S + 4 × D (at least S + 1),
                limited to 100 to 4000 ms
```

A packet is repeated for the first time after the retry timeout that the connection had when the packet was first sent, but after no more than a quarter of the [connection timeout](/systems/network-transport-timing/#connection-timeout), and no less than 100 ms. The wait then doubles with each repeat of this packet, up to the connection timeout. There is no limit on the number of repeats.

### Slow connections

If a connection gets slower than its retry timeout, every packet is repeated before its acknowledgment arrives, and there would never be a clean measurement again. So the retry timeout of the connection doubles with each round of repeats, up to 4000 ms. Several packets that are repeated in the same round only count once: a repeat doubles it only if its packet was first sent with a retry timeout at least as high as the current one.

The next clean measurement calculates the retry timeout again. Until then, S has its last value, which is also the one in the reports to the master. A connection without any value doesn't double its retry timeout.

### Unmeasured connections

A private connection without any value uses a fixed interval for the first repeat, and doubles it with each further repeat of the packet. The interval is at least 100 ms. The connection timeout is 10 seconds.

| When | Interval |
| --- | --- |
| Match started by a client, until the connections exist | 1 second |
| Match started by a client, and after loading a save during a match | The average response time of the global channel + 2 ticks, at least 1 second |
| Match in a LAN | The average response time of the global channel + 2 ticks, at least 1/4 second |

A tick is 1/60 second here.

## Connection timeout

For a connection with a value, this is calculated from the round trip and the current retry timeout:

```text
connection timeout = the higher one of
                     8 × S + 250 ms and 4 × retry timeout,
                     limited to 2 to 30 seconds
```

Because of the second part, a packet is normally sent at least three times before the timeout: immediately, after one retry timeout, and after three.

A private connection never gives up a packet. When one is older than the connection timeout and the connection was good until then, the log says `Error - Connection <house> has gone bad`, and the packet is still repeated. This line alone doesn't mean that the player is removed. That normally happens only when the match has [waited for them](/systems/network-synchronization/#waiting-for-players) for too long.

## Global channel

The global channel repeats packets at a fixed interval that doesn't double. In a match, it is the average response time of the channel + 2 ticks, but at least 1 second. After 10 seconds, a packet that wasn't acknowledged is thrown away, so that one player who doesn't answer can't block the channel.

A broadcast to everybody never has to be acknowledged. During a match, a message is sent to each player separately instead.

## Sockets and addresses

| Type of match | Packets are sent to | Port of this computer |
| --- | --- | --- |
| LAN | The address of each player, or a broadcast in the lobby | 1234 |
| Started by a client, without a tunnel | The address of each player | The port from the launch file |
| Started by a client, with a tunnel | The address of the tunnel server | Any free port |

If the port of a player is stored as 0, the game sends to the port that it uses itself. The settings for clients are on [Client launch file](/formats/spawn-ini/#multiplayer-matches).

**Same computer:** without a tunnel, the game drops all packets that come from an address of one of the computer's own network adapters, whatever the port. So two copies of the game on one computer can't play with each other through its LAN address.

**Errors:** if the socket can't send a packet, it stays the first in the queue, and the game tries again the next time.

### Tunnel

With a tunnel, every player has an ID instead of an address. The game puts the [tunnel header](/systems/network-transport-timing/#packet-layout) in front of each datagram and sends it to the server. The server has to find the recipient by the second ID, and to send the datagram on with the header. The recipient drops it if the second ID isn't its own, or if there is nothing after the header.

Inside the game, the sender's ID takes the place of the port, with the IP address 0. So the rule about the computer's own addresses doesn't apply, and two copies on one computer can play through a tunnel.

## Product ID

The product ID is `IPXGlobalConnClass::OPENTS` in `code/ipxgconn.h`. It is in every global packet, and it is the magic number of all private packets. Versions with different numbers ignore each other: they don't show each other's LAN games, and in a match started by a client, the connections never come about.

| Version | Product ID |
| --- | --- |
| 0.1.0 | `0xAA02`, the same as the original Tiberian Sun |
| 0.2.0-rc1, 0.2.0-rc2 | `0x4F02` |
| 0.2.0 | `0x4F04` |
| Current source code (0.3.0) | `0x4F03` |

Raise the product ID at most once per release cycle, together with the first change to the [commands](/systems/network-synchronization/#versions), to a packet of the global channel, or to what a network game calculates. Never use a number that a version has already had, so compare the new one with the table first, not only with the current one.

The build stops with an error if the size of `GlobalPacketType` (999 bytes) or `RemoteFileTransferType` (487 bytes) changes, as a reminder. The test `netpacket` also fails if there is a new command or if the number or size of certain commands changes. Nothing checks other changes, such as another order of the fields.
