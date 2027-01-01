---
title: Locomotion and piggybacking
summary: Creating a locomotor and temporarily replacing a unit's locomotor
category: simulation-systems
source_files:
  - code/iloco.h
  - code/ipiggy.h
  - code/loco.h
  - code/foot.h
  - code/foot.cpp
  - code/techtype.h
  - code/techtype.cpp
  - code/droppod.h
  - code/droppod.cpp
  - code/drive.cpp
  - code/walk.cpp
---

A locomotor is the object that moves a unit, such as by driving, walking or flying. New ways to move are new classes that derive from `LocomotionClass`. How the existing ones behave in the game is a [separate topic](/systems/locomotors/).

## The current locomotor

Every aircraft, infantry unit and vehicle owns one, the `std::unique_ptr<ILocomotion>` in `FootClass::Locomotion`, and buildings have none. The constructor of the unit creates it from the unit's [`Locomotor`](/keys/locomotor/) and links it with `Link_To_Object(this)`. Always link a new locomotor before using it, because it works on the unit in `LinkedTo`. While a saved game is loading, `Locomotion` is null at first.

A unit can temporarily have a [different locomotor](/internals/locomotion/#piggybacking) from the one set for its type. If the kind of movement matters, ask the current one:

```cpp
if (Locomotion_Class_ID(unit->Locomotion.get()) == ClassID_TunnelLocomotion) {
```

The ID for ships also creates a `DriveLocomotionClass`, which returns `ClassID_DriveLocomotion`. So the ID of a ship's type and of its current locomotor can be different too, and a saved game has the one for driving.

`Create_Locomotor(id)` returns a new locomotor, or null if the ID isn't registered or doesn't identify a locomotor. An ID in an INI file has 36 characters, or 38 with braces. If it is written wrong, the type keeps its previous locomotor. If it is written correctly but unknown, `Create_Locomotor` returns null, and the game crashes when it creates such a unit.

## New locomotors

1. Add a class ID to `code/classids.h` and `code/classids.cpp`. It is also what modders enter for `Locomotor`.
2. Derive a class from `LocomotionClass` (`code/loco.h`), with a constructor without arguments. `code/teleport.cpp` is a short example.
3. Override `Class_ID()` and `In_Which_Layer()`, which have no version in the base class.
4. Override the functions from the table below for which the default is wrong. The compiler doesn't report a missing one.
5. Write `Serialize` for its members, as for [other classes](/internals/class-hierarchy/#saving).
6. Add a `REGISTER_CLASS` line in `RegisterClasses()` (`code/startup.cpp`). Without it, neither `Locomotor` nor a saved game can create it.
7. Raise the [save version](/internals/class-hierarchy/#save-version) if existing units change, or if their saved data does.

These are the defaults of `LocomotionClass`. All others are in `code/loco.h` and `code/loco.cpp`:

| Function | Default |
| --- | --- |
| `Process()` | Moves nothing, returns `true` |
| `Move_To()`, `Stop_Moving()`, `Do_Turn()` | No effect |
| `Is_Moving()` | `false` |
| `Is_Moving_Now()` | Result of `Is_Moving()` |
| `Destination()` | `COORD_NONE` |
| `Head_To_Coord()` | Position of the unit |
| `Can_Enter_Cell()` | `MOVE_OK` for every cell |
| `Can_Fire()` | `FIRE_OK` |
| `Is_Ion_Sensitive()` | `false` |
| `Is_To_Have_Shadow()` | `true` |
| `Power_On()`, `Power_Off()`, `Is_Powered()` | Work, and return whether the power is on. It is on at first |
| `Draw_Matrix()` | The direction of the unit's body |
| `Shadow_Matrix()` | The same, and the slope of the cell |
| `Get_Track_Number()`, `Get_Track_Index()`, `Get_Speed_Accum()` | -1 |

### Processing

`FootClass::AI` calls `Process()` once per frame, but not while the unit is sinking, falling or in a tunnel of the map. `Process()` can remove the unit. If `Process()` removes the unit, `FootClass::AI` returns immediately. Other callers of `Process()` should do the same.

A locomotor that replaces itself in `Process()` has to exist until the function returns. `DropPodLocomotionClass::Process` puts it into a local `std::unique_ptr` for that.

### Special cases

These functions compare class IDs. If a new locomotor needs the same special treatment as an existing one, add its class ID to the corresponding checks:

| Function | Locomotor | Special case |
| --- | --- | --- |
| `BuildingClass::Do_MISSION_UNLOAD` | Drive, Tunnel | Use the exit track of a war factory. All others get a destination outside |
| `BuildingClass::Do_MISSION_REPAIR` | Hover | May be further from the center of a service depot |
| `UnitClass::Per_Cell_Process` | Hover | Arrival on a service depot |
| `FootClass::Assign_Destination` | Hover | Delay before it looks for a path |
| `FootClass::In_Air`, `FootClass::On_Ground` | Hover | Never in the air |
| `FootClass::Approach_Target` | Jumpjet | Approaches a target like an aircraft |
| `InfantryClass::Is_JumpJet` | Jumpjet | `true` for infantry with `JumpJet=yes` while its current locomotor is Jumpjet, also on the ground |
| `InfantryClass::Assign_Destination` | Walk | New destination for a jumpjet that is walking |
| `InfantryClass::Draw_It` | Drop pod | Draws the pod |
| `UnitClass::Assign_Destination` | Drive, Tunnel | Subterranean vehicle that drives or digs |
| `_Can_Burrow` in `code/reinf.cpp` | Tunnel, from the type | Reinforcements that come out of the ground |

### Sync checksum

The members of a locomotor aren't part of the [sync checksum](/internals/class-hierarchy/#sync-checksum). Only the ID in the unit's type is, together with the path, the speed and some other values of the unit. If a locomotor calculates something different on two computers, the game notices it during the match when the position or facing of the unit is different. An [out-of-sync report](/using/out-of-sync-reports/) has the results of `Get_Track_Number()`, `Get_Track_Index()` and `Get_Speed_Accum()`.

## Piggybacking

A locomotor can move a unit for some time in place of its usual one and store the usual one until it takes over again. Such a carrier implements `IPiggyback` (`code/ipiggy.h`). Only the Drive, Walk and Drop pod locomotors do. `Piggyback_Of(locomotor)` returns this interface, or null for all other locomotors.

| Function | Effect |
| --- | --- |
| `Begin_Piggyback(p)` | Moves the locomotor in `p` into the carrier and returns `true`. If `p` is null or the carrier already has one, it returns `false`, and `p` doesn't change |
| `End_Piggyback()` | Returns the stored locomotor and removes it from the carrier. Null if there is none |
| `Is_Piggybacking()` | `true` if it has one |
| `Is_Ok_To_End()` | `true` if it has one and may return it now |

### Starting

`FootClass::Link_DropPod` shows the order:

```cpp
std::unique_ptr<ILocomotion> old = std::move(Locomotion);
std::unique_ptr<ILocomotion> carrier =
	Create_Locomotor(ClassID_BallisticLocomotion);
carrier->Link_To_Object(this);
Piggyback_Of(carrier.get())->Begin_Piggyback(old);
Locomotion = std::move(carrier);
```

The stored locomotor is still linked to the unit. A carrier can also store another carrier. The game does this in these cases:

| Unit | Carrier | Where |
| --- | --- | --- |
| Reinforcements by drop pod, and the drop pod superweapon | Drop pod | `FootClass::Link_DropPod` |
| Subterranean vehicle that leaves a war factory | Drive | `BuildingClass::Do_MISSION_UNLOAD` |
| Subterranean vehicle on the ground with a new destination that it [drives to](/systems/locomotors/#digging-or-driving) | Drive | `UnitClass::Assign_Destination` |
| Jumpjet with a new destination that it [walks to](/systems/locomotors/#flying-or-walking) | Walk | `InfantryClass::Assign_Destination` |

The last two only happen if the unit isn't moving. An immediate order can first set a subterranean vehicle's destination to a waypoint on its route. In that case, the waypoint determines whether the vehicle drives or digs.

### Ending

After `Process()`, `FootClass::AI` asks `Is_Ok_To_End()` in every frame, and puts the stored locomotor back if it is `true`. A carrier has to return `false` until it has really finished, or it is replaced in the same frame. `Enter_Idle_Mode`, `Do_MISSION_ENTER` and `InfantryClass::Assign_Destination` also ask it in some cases.

| Carrier | `Is_Ok_To_End()` is `true` |
| --- | --- |
| Drive | When it isn't moving and isn't locked |
| Walk | When it isn't moving and no step is in progress |
| Drop pod | Never |

`Lock()` and `Unlock()` prevent the end for a short time, such as while a unit leaves its team. They only have an effect for Drive.

Some code ends it without this check:

- A drop pod ends it when it lands: it takes the unit off the map, puts the stored locomotor back, and places the unit again. If the unit can't be placed there, it explodes and is deleted. If the drop pod has no stored locomotor, it is still the unit's locomotor after that. A drop pod ignores a new destination while it falls.
- `AircraftClass::Drop_Off_Cargo` gives the vehicle a new locomotor of its type, and deletes the current one and what it stores.

## Saving

`FootClass::Serialize` writes the locomotor as an object with its class ID and length. A new carrier also has to save the locomotor that it stores, or the unit loses it when a saved game is loaded:

```cpp
bool haspiggy = (Piggybacker != nullptr);
stream.Serialize(haspiggy);

if (haspiggy) {
	if (stream.Is_Saving()) {
		Save_Object(stream, Piggybacker.get());
	} else {
		Piggybacker = Load_Locomotor(stream);
	}
}
```

If the saved object isn't a locomotor or its length is wrong, the game can't be loaded.
