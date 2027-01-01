---
title: Radio contact protocol
summary: How units and buildings send each other messages, for example to enter, dock or repair
category: simulation-systems
source_files:
  - code/radio.hh
  - code/radio.h
  - code/radio.cpp
  - code/object.cpp
  - code/techno.cpp
  - code/foot.cpp
  - code/unit.cpp
  - code/aircraft.cpp
  - code/building.cpp
  - code/swizzle.h
  - code/savestream.h
---

Units and buildings use radio messages to work together, for example when a harvester unloads or infantry enters a transport. Radio messages have nothing to do with EVA or chat and aren't sent over the network.

`Transmit_Message` of `RadioClass` (`code/radio.cpp`) sends a message. It directly calls `Receive_Message` of the receiver and returns its answer. The receiver can send messages too before it answers, even to the sender. **Check everything again after sending a message**, because the contact, the mission or the destination of both can be different.

## Contact state

Each unit and building can be in contact with one other. `In_Radio_Contact()` tells whether it is, and `Contact_With_Whom()` returns the other one as a `TechnoClass *`. Normally, the contact is mutual.

### Starting a contact

`RADIO_HELLO` starts a contact. Only `RadioClass::Receive_Message` answers it, and accepts it if all of these are true:

- The receiver isn't destroyed: its `Strength` isn't 0.
- It has no contact or is already in contact with the sender.
- Both houses consider each other allies.

It doesn't check whether the receiver has room, or is the right kind of building. Send `RADIO_CAN_LOAD` first to find out.

`Transmit_Message` always ends the sender's previous contact before it sends `RADIO_HELLO`, even one with the same receiver. If the new one is rejected, the sender has no contact anymore.

### Ending a contact

`RADIO_OVER_OUT` ends the contact and the [tether](/internals/radio/#tethers) of both. An object that leaves the map must send it while both objects still exist. The existing classes do this in these places:

- `RadioClass::Limbo`, when the object leaves the map
- `Detach_All` of units and buildings, when they are deleted. If they only change their owner or cloak, the contact ends if the two aren't allies anymore

A class that overrides one of them has to call the version of its base class. When an object is deleted, `RadioClass::Detach` also clears the contact of others that still refer to it, but without a message.

Infantry that enters a hospital or an armory starts the contact again after `Limbo()`, because the building needs it for the treatment.

From an object that isn't the contact, `RADIO_OVER_OUT` doesn't end the contact, but has the other effects: the tether ends if the sender has one too, a building goes back to its idle animation, and a vehicle on `MISSION_RETURN` goes on guard.

### Tethers

`IsTethered` means that two objects are in the middle of a maneuver, for example a harvester at the refinery or a new vehicle in a war factory. `RADIO_TETHER` sets it for the receiver, which sends the message back, so both have it. `RADIO_UNTETHER` clears it in the same way. If nothing changes, the answer is `RADIO_STATIC`. The game doesn't store with whom an object is tethered.

## Sending messages

`Transmit_Message(message, param, to)` has these results:

| Message | Receiver | Result |
| --- | --- | --- |
| Any, without `to` | The contact | Answer of the contact, or `RADIO_STATIC` without a contact |
| Any, with `to` | `to` | Answer of `to`. The message itself doesn't make the receiver the contact, except for `RADIO_HELLO`, but the receiver can start a contact before it answers |
| `RADIO_HELLO` | `to` | `RADIO_ROGER`, or `RADIO_NEGATIVE` for every other answer |
| `RADIO_OVER_OUT` to the contact | The contact | The sender's contact is cleared before the message is sent |

Only units and buildings should send messages, and only to a receiver that expects this kind of sender. Many handlers use the sender without a check, some of them as a unit. For example, only units should send `RADIO_DOCKING`.

### Parameter

`param` is an `intptr_t &` that both sides can read and write. Its meaning depends on the message, and nothing checks it:

| Message | `param` |
| --- | --- |
| `RADIO_MOVE_HERE` | The destination, a pointer to an object or a `CellClass`. An aircraft needs one that isn't null |
| `RADIO_NEED_TO_MOVE` | The receiver writes its current destination (`NavCom`) into it |
| `RADIO_ATTACK_THIS` | The target, a pointer to an object |
| `RADIO_DOCKING` | Not read, but the receiver can write a destination into it |
| All others | Not used |

Without `param`, `Transmit_Message` uses the global variable `LParam`, which other messages can change during the call. Always pass a separate variable for a message that uses it.

## Receiving messages

The class of the receiver answers first, then its base classes: `UnitClass` or `AircraftClass`, `FootClass`, `TechnoClass`, `RadioClass` and `ObjectClass`. For a building, `BuildingClass` comes directly before `TechnoClass`. `InfantryClass` has no version. If none of them handles the message, the answer is `RADIO_STATIC`.

A handler that returns without calling the base class skips everything there. `RadioClass` remembers the last three messages that get to it, a repeated one only once, for the display in Debug builds.

### New messages

Add new messages to `code/radio.hh` directly before `RADIO_COUNT`, because saved games contain the numbers. Add a string at the same position in `RadioClass::Messages` (`code/radio.cpp`), where `RADIO_WANT_RIDE` doesn't have one yet. Then handle it in `Receive_Message` of the classes that should answer.

## Messages and responses

The names in this table start with `RADIO_`.

| Message | Meaning and answer |
| --- | --- |
| `STATIC` | Answer: no receiver, or the message isn't handled |
| `ROGER`, `NEGATIVE` | Answers: yes and no |
| `HELLO`, `OVER_OUT` | Start and end a [contact](/internals/radio/#contact-state) |
| `TETHER`, `UNTETHER` | Start and end a [tether](/internals/radio/#tethers) |
| `CAN_LOAD` | Can the sender enter? See the next table |
| `DOCKING` | Sent again and again by a unit that wants to enter. The receiver sends the next orders. `ROGER` means go on. With every other answer, the unit gives up, unless it is tethered. See the next table |
| `NEED_TO_MOVE` | `ROGER` if the receiver has no destination or isn't moving, `NEGATIVE` if it is on its way |
| `MOVE_HERE` | Go to `param`. `ROGER` if it goes there, `YEA_NOW_WHAT` if it is already in this cell. An aircraft never answers `YEA_NOW_WHAT`. If the destination is a building that doesn't answer `CAN_LOAD` with `ROGER`, the aircraft answers `NEGATIVE`, but its destination can already have changed |
| `BACKUP_NOW` | Tethers. A vehicle also turns to the east, and sends `IM_IN` to its contact when it stands there |
| `IM_IN` | The sender has arrived. See the next table |
| `UNLOAD` | Tethers |
| `HOLD_STILL` | Tethers. A vehicle also stops, forgets its target and its route, and sleeps. If it has no tether or no contact, it also tries to start a contact with the sender |
| `UNLOADED` | The sender is out of the way. Ends the tether and the contact. A war factory and a service depot answer `RUN_AWAY`. A service depot only answers `ROGER` and changes nothing while the unit is less than 1.5 cells away. A tethered carryall on `MISSION_MOVE` answers `NEGATIVE` if the sender is its cargo or destination |
| `RUN_AWAY` | Leave. A unit gives up its destination if it is the contact, and changes from sleeping or entering to guard. Without a destination, it scatters, unless it is turning. A harvester that is unloading goes back to harvesting. The answer is `STATIC` |
| `BUILDING`, `COMPLETE` | To a construction yard: a building is being built, and is finished |
| `REPAIR` | Repair one step. `ROGER` if there is more to do, `ALL_DONE` if it is finished, `CANT` without enough money, `NEGATIVE` if the unit has a destination, or isn't damaged. Also removes limpet mines. A unit with `ManualReload=yes` that needs ammo is first refilled, with the answer `NEGATIVE` |
| `RELOAD` | Add one shot. `ROGER`, or `NEGATIVE` if it is full. An aircraft with a target and at least half of its ammo, rounded down, answers `ROGER` but doesn't reload |
| `PREPARED` | To an aircraft: can it attack? `ROGER` if it has no target, and either all its ammo on the ground or some in the air |
| `ALL_DONE` | To an aircraft: `ROGER` if it has all its ammo, otherwise `NEGATIVE` |
| `ON_DEPOT` | `ROGER` if the sender is the building on the cell of the receiver, otherwise `NEGATIVE` |
| `WANT_RIDE` | From a carryall to a vehicle. `NEGATIVE` if the vehicle is unloading, tethered or in a tunnel, or if its destination is under a bridge, unless it is driving onto the bridge |
| `TRYING_TO_LOAD` | `ROGER` if the receiver has or gets the enter mission, otherwise `STATIC` |
| `REDRAW` | Draw yourself again. `ROGER`, but a war factory doesn't do it |

`PICK_UP`, `DELIVERY`, `ARE_REFINERY` and `ATTACK_THIS` are never sent. `NEED_REPAIR` is sent, but no class handles it, so the answer is always `STATIC`.

### Entering

These are the answers to the messages of a unit that enters something:

| Receiver | `CAN_LOAD` | `DOCKING` | `IM_IN` |
| --- | --- | --- | --- |
| Transport vehicle | `ROGER` if the unit fits, `NEGATIVE` if it doesn't. Also `NEGATIVE` if the transport is on water or a beach. `STATIC` for a vehicle that wants to enter a transport without `IsVehicleTransport=yes` | `NEGATIVE` if the transport is moving or has a destination, or if the unit isn't its contact and doesn't fit. `STATIC` if its contact doesn't fit | `ATTACH`, closes its door if it is full |
| Transport aircraft | The same, but water and beaches don't matter | `ROGER` if the unit fits, otherwise `STATIC` | `ATTACH`, closes its door if it is full |
| Service depot | `ROGER` for a vehicle or aircraft, `NEGATIVE` if it already stands on it | `NEGATIVE` if it is off | `ROGER`, starts the repair, and the unit sleeps |
| Helipad | `ROGER` for an aircraft, otherwise `NEGATIVE` | `NEGATIVE` if it is off. With `UnitReload=yes`, also if it is in contact with another aircraft that isn't full yet or hasn't landed | As for a service depot, with `UnitReload=yes` |
| Hospital, armory | `NEGATIVE` if it has no uses left, for healthy infantry at a hospital, and for elite infantry at an armory. Otherwise `ROGER` for infantry | `NEGATIVE` if it is off or has no uses left | As for a service depot |
| Refinery | `NEGATIVE` if it is in contact with another unit. Otherwise `ROGER` for a harvester, and `STATIC` for all others and while something is unloading. With `ScenarioInit`, another contact or cargo doesn't matter | `NEGATIVE` if it is off | `ROGER`, and the harvester gets `MISSION_UNLOAD` |

- Units with `Passengers=0`, and units and buildings that aren't allied, answer `CAN_LOAD` with `STATIC`.
- A building also answers `CAN_LOAD` with `NEGATIVE` while it is being built or sold, or is switched off, and `IM_IN` with `NEGATIVE` while it is being sold.
- In all cases that aren't in the column for `DOCKING`, the answer to it is `ROGER`, even if the unit has to wait.
- `STATIC` doesn't mean that the answer will always be the same.
- `ATTACH` doesn't check whether there is room, so check `Can_Fit_Passenger` before sending `IM_IN`.
- Aircraft also send `DOCKING` to the building where they want to land, but choose the place and the approach themselves.
- Infantry that enters a transport only sends `CAN_LOAD`, and then goes in without `IM_IN`. Vehicles send `IM_IN` before they are part of the cargo.
- Only a vehicle starts the contact when it gets `DOCKING`. A transport aircraft must already be in contact with the sender when it receives `DOCKING`, or the game can crash.

## Harvester example

This is what happens when a harvester with an order to unload gets to a [refinery](/systems/harvesting/). A vein harvester and its building with `Weeder=yes` do the same:

1. The harvester has `MISSION_ENTER`. On every update of it, it sends `DOCKING` to its contact, or without one to its `ArchiveTarget`.
2. If the refinery is off, it answers `NEGATIVE`. The harvester ends the contact and gives up, unless it is tethered. If the refinery is on, the answer is always `ROGER` at the end.
3. If the refinery has no contact, it sends `HELLO` to the harvester.
4. The refinery sends `NEED_TO_MOVE` to its contact. If the answer is `ROGER` or the contact has a destination other than the cell of `Docking_Coord()`, it sends `MOVE_HERE` with the dock cell, `Get_Cell() + Cell(2, 1)` of the building.
5. When the harvester is in this cell, it answers `YEA_NOW_WHAT`. The refinery sends `TETHER` to its contact and `BACKUP_NOW` to the sender of `DOCKING`.
6. The harvester turns to the east. When it isn't moving anymore, and still has the tether and `MISSION_ENTER`, it sends `IM_IN`. The refinery gives it `MISSION_UNLOAD`.

A second harvester that sends `DOCKING` meanwhile also gets `ROGER`, but no contact. It asks again on every update until the refinery is free. Harvesters that work automatically wait in a different way: they remain on `MISSION_HARVEST` near the refinery, and only change to `MISSION_ENTER` after a `HELLO` was accepted.

## Saved games and checksum

`Radio` only refers to the contact and doesn't own it. Saved games contain the contact and the last three messages. `RadioClass::Compute_CRC` adds the ID and the RTTI of the contact to the [sync checksum](/internals/class-hierarchy/#sync-checksum), so only code that runs on all computers in the same way may start or end a contact.
