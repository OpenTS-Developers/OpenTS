---
title: Transports
summary: "How units get in and out of transports, what happens to them when the transport is lost, and how to set up carryalls and paratroopers."
category: units-movement
keys:
  - Carryall
  - ChuteSound
  - EnterTransportSound
  - IsVehicleTransport
  - Landable
  - LeaveTransportSound
  - MaxPips
  - Parachute
  - Passengers
  - Pip
  - PipScale
  - Size
  - SizeLimit
  - Totable
---

There are three ways to carry units:

| To carry | Use |
| --- | --- |
| Infantry, or several vehicles | [A transport](/systems/transports/#setting-up-a-transport) with `Passengers` |
| One vehicle by air | [A carryall](/systems/transports/#carryalls), an aircraft with `Carryall=yes` |
| Infantry that lands by parachute | [An armed transport aircraft](/systems/transports/#parachutes) |

## Setting up a transport

Infantry can enter vehicles and aircraft that have room for passengers. Vehicle transports can also carry other vehicles:

```ini title="rules.ini"
[SOMETRANSPORT]         ; UnitType or AircraftType
Passengers=0            ; integer, room for passengers, set it above 0
SizeLimit=1             ; integer, highest Size of a single passenger
IsVehicleTransport=no   ; boolean, yes for vehicles as passengers, UnitTypes only
Landable=no             ; boolean, yes: players can control the aircraft

[SOMEPASSENGER]         ; InfantryType or UnitType
Size=1                  ; integer, 0 or more, room that it takes
```

The `Size` of all passengers together can't be higher than `Passengers`. By default, a vehicle takes as much room as one infantry unit. Give larger vehicles a higher `Size`, and raise the `SizeLimit` of the transport to match. A higher `Passengers` alone doesn't let larger units in.

Without [`Landable=yes`](/keys/landable/), players can't select the aircraft.

## Boarding

Infantry and vehicles can enter transports of their owner and of allies, if the alliance is mutual. They still belong to their owner. An aircraft has to be on the ground.

```ini title="rules.ini"
[SOMETRANSPORT]         ; UnitType or AircraftType
EnterTransportSound=    ; VocType, for every passenger that enters
```

The no-enter cursor appears if:

- the passenger is too large, or there isn't enough room left
- the transport is moving
- the transport is a vehicle on water or on a beach
- the transport is an aircraft that is docked at a building, such as a helipad
- the transport is a carryall with a vehicle aboard
- the transport is on a team, and its `TeamType` doesn't have [`Loadable=yes`](/keys/loadable/)

Infantry can enter at the same time, but vehicles enter one after the other. If the transport is full before everyone is aboard, the others move away from it. If the transport moves in the meantime, units that haven't reached it yet can stop and need a new order.

[Infantry that repairs vehicles](/systems/repair/#healing-targets) repairs a damaged transport instead of entering it. To let it enter, the player holds the force-move key (Alt).

## Unloading

To unload a transport, the player selects it and clicks it again, or presses the [Deploy Object](/commands/deployobject/) hotkey, which also works for several transports.

```ini title="rules.ini"
[SOMETRANSPORT]         ; UnitType or AircraftType
LeaveTransportSound=    ; VocType, for every passenger that gets out
```

The passengers get out one at a time. The last one that entered gets out first.

**Vehicles** turn their rear to a free cell next to them and unload there. If a passenger can't enter any of the cells around the transport, it stays aboard, and so do the remaining ones. The game can overlook a free cell, so turn the transport in another direction if it doesn't unload. A vehicle can't unload its passengers on, under or right next to a bridge, or near a tunnel entrance. On water next to land, clicking the transport normally doesn't unload infantry, but the hotkey does.

**Aircraft** land first. They can't unload on a building, such as a helipad, or anywhere the passengers can't stand. If there is no free cell around the aircraft, it waits until there is one.

A transport that is disabled by an EMP can't unload.

## Losing a transport

What happens to the passengers depends on how the transport is lost:

- **Vehicle destroyed, or aircraft destroyed on the ground:** the passengers usually get out unharmed. They die if they can't stand in the cell of the transport, such as infantry on water or on a landing pad, or if there is no room for them there. They also die if a vehicle leaves a [wreck](/systems/destruction-and-debris/#vehicle-wrecks), or if the transport is destroyed by a [laser fence](/systems/walls-and-gates/#laser-fences), a [firestorm wall](/systems/laser-fences/), a collapsing bridge or the [Self destruct](/mapping/missions/tmission-self-destruct/) mission of a team. If no passenger gets out, the [crew](/systems/destruction-and-debris/#vehicle-and-aircraft-crews) sometimes does.
- **Aircraft destroyed in the air:** all passengers die. A carryall also loses its vehicle, with everyone inside.
- **Sold on a service depot:** the passengers are lost, and the refund is only for the transport. Unload it first.
- **Stolen by a [vehicle thief](/systems/capture/):** the passengers stay aboard and still belong to their old owner, even when the new owner unloads them.

## Passenger pips

A selected transport can show its passengers as pips:

```ini title="rules.ini"
[SOMETRANSPORT]         ; UnitType or AircraftType
PipScale=none           ; PipScaleType, set it to Passengers
MaxPips=                ; integer, default: Passengers, but at most 5

[SOMEINFANTRY]          ; InfantryType
Pip=green               ; empty, green, yellow, white, red or blue
```

Each passenger fills as many pips as its [`Size`](/keys/size/#scope-aircrafttype), but at least one. Infantry has the color of its `Pip`, vehicles are always green, and free room is empty.

The last passenger that entered comes first. If `MaxPips` is lower than `Passengers`, the passengers that entered first may not be shown.

## AI and reinforcements

The AI only uses transports in teams. The script of the team needs [Load onto Transport](/mapping/missions/tmission-load/) to get the members aboard, and [Unload](/mapping/missions/tmission-unload/) to let them out.

When a [Reinforcements](/mapping/actions/taction-reinforcements/) trigger action brings a team with a transport, the other members are normally already aboard. `Passengers`, `Size`, `SizeLimit` and `IsVehicleTransport` don't limit them, so the transport can bring any number of infantry and vehicles. If the team has several transports, all passengers are in one of them.

## Carryalls

A carryall is an aircraft that picks up a vehicle and drops it off somewhere else, one vehicle at a time:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Carryall=no             ; boolean, yes: can pick up vehicles
Landable=no             ; boolean, yes: players can control it

[SOMEVEHICLE]           ; UnitType
Totable=yes             ; boolean, no prevents carryalls from picking it up
```

Without [`Landable=yes`](/keys/landable/), players can't select the carryall. It doesn't need `Passengers`.

Carryalls can pick up vehicles of their owner and of allies, if the alliance is mutual. A transport is picked up with its passengers.

### Pickup and drop-off

To pick up a vehicle, the player selects an empty carryall and clicks the vehicle. This doesn't work while the vehicle is being repaired, is letting passengers in or out, is in a tunnel, is under a bridge, or is still in the war factory. After the order, the vehicle waits for the carryall. A new order for the carryall or a move order for the vehicle cancels the pickup.

With the vehicle aboard, the carryall hovers just above the ground until it gets a move order. There, enemies attack it like a unit on the ground. It normally drops the vehicle off at its destination, or in another cell nearby. As long as the vehicle can't be placed there, it stays aboard. To drop it off right below the carryall, but not on a building, the player clicks the carryall again or presses the [Deploy Object](/commands/deployobject/) hotkey.

A carryall can also bring a damaged vehicle directly to a [service depot](/systems/repair/#service-depots). A harvester that is dropped off on the ground starts harvesting immediately.

The AI doesn't use carryalls for its harvesters.

## Parachutes

An aircraft with passengers drops one of them by parachute each time it would fire its weapon:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Passengers=0            ; integer, above 0
Landable=no             ; boolean, yes: players can control it
Primary=                ; WeaponType, required, for targets on the ground
Ammo=-1                 ; integer, -1 is unlimited, don't set it to 0
Salvo=-1                ; integer, passengers per round of Ammo

[SOMEWEAPON]            ; WeaponType
Range=0                 ; float, cells, above 2 unless the aircraft strafes

[AudioVisual]
Parachute=              ; AnimType
ChuteSound=             ; VocType, for every passenger that is dropped
```

The player loads the aircraft on the ground, then orders it to attack a target on the ground, or a cell with Ctrl. The weapon itself only fires when nobody is aboard anymore.

The passengers land below the aircraft, on a bridge if there is one, and not at the target, so a short `Range` brings them closer to it. A passenger that can't land there, such as infantry above water, a building or the edge of a bridge, stays aboard, and the next shot tries again with the same one.

For each round of `Ammo`, the aircraft tries to fire `Salvo` times. Each time, it drops one passenger instead, if it can. With the default `Salvo=-1`, that is up to 5 times if it [strafes](/keys/attackcontroller/), and 2 times otherwise.

Aircraft that arrive as reinforcements with passengers have no ammo, so they can't drop them by parachute. Let them land and [unload](/systems/transports/#unloading) instead.
