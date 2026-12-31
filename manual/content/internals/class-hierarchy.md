---
title: Object and type system
summary: The classes of the engine, and what a new class or member needs for saved games and network games
category: architecture
source_files:
  - code/abstract.h
  - code/abstract.cpp
  - code/abstype.h
  - code/abstype.cpp
  - code/object.h
  - code/object.cpp
  - code/objtype.h
  - code/objtype.cpp
  - code/mission.h
  - code/radio.h
  - code/techno.h
  - code/foot.h
  - code/aircraft.h
  - code/techtype.h
  - code/techtype.cpp
---

Units, houses, triggers and most other parts of a match are C++ classes that derive from `AbstractClass`. The settings from the INI files are in separate classes, the types, which all objects of one kind share. A new class or member only works in saved games and network games if it is also added in several other places.

## New classes

A class that is saved and has a list with all its objects needs these additions. `FactoryClass` (`code/factory.cpp`) is an example of an object, and `ArmorTypeClass` (`code/armortype.cpp`) of a type.

1. A number in `RTTIType` (`code/rtti.hh`), directly before `RTTI_COUNT`, a name in the table of `code/_rtti.cpp`, and an override of `Fetch_RTTI()`.
2. A class ID in `code/classids.h` and `code/classids.cpp`, an override of `Class_ID()`, and a `REGISTER_CLASS` line in `RegisterClasses()` (`code/startup.cpp`).
3. A constructor without arguments, because loading creates the object with it. This one and all other constructors have to add the object to the list. Loading doesn't do that.
4. `Create_ID()` in the constructor that creates new objects, if the object exists on all computers of a network game. See [IDs](/internals/class-hierarchy/#ids).
5. A destructor that calls `Detach_This_From_All(this)` and removes the object from the list. The destructor of the concrete class has to do it, because the call needs `Fetch_RTTI()`, which a base class doesn't have.
6. `Serialize`, and `Post_Load` if necessary. See [Saving](/internals/class-hierarchy/#saving).
7. `Save_Vector` in `Put_All` and `Load_Vector` in `Get_All` (`code/saveload.cpp`), at the same position in both.
8. `Compute_CRC`, and the list in `OBJECT_HEAP_LIST` (`code/objheaps.hh`). Objects with an ID also go into `OBJECT_HEAP_LIST_INSTANCES`, and types with a name into `OBJECT_HEAP_LIST_TYPES`. See [Sync checksum](/internals/class-hierarchy/#sync-checksum).
9. `Detach`, if the class has pointers to other objects. See [Pointers to objects](/internals/class-hierarchy/#pointers-to-objects).
10. For objects, a loop in `Delete_All_Objects` (`code/init.cpp`), which empties the lists before the next match. Classes that derive from `ObjectClass` don't need it.
11. For types, three places in `code/rules.cpp`: `RulesClass::Addition` creates the types from their list in the INI file, `RulesClass::Objects` calls `Read_INI` for each of them, and `RulesClass::Initialize` deletes them before the rules are read again.
12. A new save version. See [Save version](/internals/class-hierarchy/#save-version).

### New members

A new member of an existing class needs less:

- A value in every constructor.
- A line in `Serialize`, and a new [save version](/internals/class-hierarchy/#save-version).
- A line in `Compute_CRC`, if it is the same on all computers.
- A line in `Detach`, if it is a pointer to an object. The class may also need an entry in another [list](/internals/class-hierarchy/#pointers-to-objects).
- A line in `Read_INI`, if it is a setting from an INI file.

A member belongs in the class whose objects can have different values: a runtime class if every unit has its own, or a type if all units with the same INI section share it. Values for the whole match go into `ScenarioClass`, and rules without a type into `RulesClass`.

## Saving

`Serialize` both writes and reads. It first calls the version of the base class, and then lists every member in the order of the header:

```cpp
void EMPulseClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(CellID);
	stream.Serialize(Spread);
	stream.Serialize(CreationFrame);
	stream.Serialize(Duration);
}
```

Bit fields use `SERIALIZE_BIT(stream, Member)`. These rules apply to pointers:

- The pointer has to be serialized directly in the member, never through a local variable, because its value is only filled in after all objects are loaded.
- The object that it points to has to be in the save too. Otherwise, loading fails with `SWIZZLE: Nothing announced ID` in the debug log.
- A union can only be written as a block if none of its members is a pointer.

`Post_Load` restores what isn't in the save, such as artwork, tables, or the place on the map. It calls the version of the base class first and doesn't use the stream. It runs directly after the object is read without an error, before its pointers are valid. **Don't use pointers to other saved objects in `Post_Load`.** Work that needs them goes into `Post_Load_Game()`, which runs after everything is loaded.

These messages in the debug log normally show a mistake in the code:

| Message | Cause |
| --- | --- |
| `Save record at <position> names a class this build does not register` | `REGISTER_CLASS` is missing. Saving works without it |
| `Save record of <class> at <position> is <n> bytes but <m> were read` | `Serialize` doesn't read the same members that it wrote |
| `Save record at <position> claims <n> bytes, past the end of the save` | The file is damaged or cut off |
| `Save record of <class> at <position> is not the class expected there` | `Put_All` and `Get_All` have a different order |
| `SWIZZLE: Nothing announced ID <ID>, wanted by a <class> slot in <object> record` | A pointer to an object that isn't in the save |

Overlays, smudges and tiles are saved as part of the map and not as objects, and `VeinholeMonsterClass` has its own `Save_All` and `Load_All`. They aren't examples for a new class.

### Save version

The game only loads saves of the same version. Win32 and x64 have the same version, but [their saves aren't meant to be exchanged](/using/compatibility-and-saves/#win32-and-x64). Raise `GameVersionSerial` (`code/saveload.cpp`) by one if a change affects what `Serialize` writes or what the simulation computes. The test `saveserial` fails if a function for saving or for the checksum has changed, until `tests/saveserial/functions.txt` is updated. It doesn't notice a member that only gets another type in the header.

The first change in a release cycle that affects what a network game computes also raises `OPENTS` in `code/ipxgconn.h`. Later ones in the same cycle don't. The complete rules for `GameVersionSerial` and the layout of the file are in [`docs/SAVE-FORMAT.md`](https://github.com/OpenTS-Developers/OpenTS/blob/main/docs/SAVE-FORMAT.md#versions).

## Sync checksum

At the start of a network game, all computers compare checksums of their objects and types, which `Compute_CRC` calculates. An [out-of-sync report](/using/out-of-sync-reports/) has them too, so that you can see which objects are different. During the match, the game only compares [positions, facings and a few other values](/systems/network-synchronization/#checksums).

`Compute_CRC` calls the version of the base class first, and then adds the members that are the same on all computers. `AbstractClass` adds the ID, and `AbstractTypeClass` the INI name.

- Without a member in `Compute_CRC`, a report doesn't show that it is different.
- A member that is only meant for the local player, such as a selection, must not be in it, because it can be different without a mistake.
- Without its list in `OBJECT_HEAP_LIST`, the objects of a class are compared neither at the start nor in the report. The two other lists are for the parts of an out-of-sync report that compare single objects and types. `WaypointPaths` isn't in there because each player only has their own paths.

## Pointers to objects

When an object is removed, `Detach_This_From_All` calls `Detach` of the objects that could point to it. A class with a pointer to another object needs both of these, or the pointer refers to freed memory later:

- An override of `Detach(target, all)` that calls the version of the base class and clears the pointer if it is `target`.
- An entry in the list for the kind of object that it points to. The constructors add it, and the destructor removes it:

| Removed object | Whose `Detach` is called |
| --- | --- |
| `HouseClass` | `HousePtrTracker`, `Logic` |
| `AnimClass` | `AnimPtrTracker` |
| Every other `ObjectClass` | `ObjectPtrTracker`, `TacticalMap`, `Logic` |
| `AbstractTypeClass` | `AbstractTypePtrTracker`, `Rule` |
| `TagClass` | `TagPtrTracker`, `Map`, `Logic` |
| `TriggerClass` | `TriggerPtrTracker` |
| `FactoryClass` | `FactoryPtrTracker`, `Map` |
| `TEventClass`, `TActionClass` | `EventActionPtrTracker` |
| `WaypointPathClass` | `WaypointPathPtrTracker` |
| `TeamClass` | `TeamPtrTracker` |
| All others, such as `CellClass`, `ScriptClass`, `LightSourceClass`, `SuperClass`, `TubeClass` | None |

Classes that derive from these are already in some lists:

- `ObjectClass`: `ObjectPtrTracker`, `AbstractTypePtrTracker`, `TagPtrTracker`
- `TechnoClass`: also `HousePtrTracker`
- `FootClass`: also `TeamPtrTracker`
- `BuildingClass`: also `AnimPtrTracker`, `FactoryPtrTracker`

An animation is an `ObjectClass`, but a pointer to it needs `AnimPtrTracker`.

If `all` is `false`, the target still exists, for example after it has cloaked or changed its owner. A class then normally clears it as a target, but not as cargo. The [radio contact](/internals/radio/#ending-a-contact) only ends if the two are no longer allies. With `all` set to `true`, it clears every pointer to the object.

`Detach_This_From_All` also clears some pointers of the map and the display directly, such as the building that the player is placing and the object under the mouse pointer.

## Deleting objects

`Delete_Me()` removes an object from the map, calls `Detach_This_From_All` and sets `IsActive` to `false`. The memory is freed at the end of the frame. **Don't use `delete` on an `ObjectClass` during a frame**, because other code can still be working with it.

Until then, the object is in lists such as `Technos` or `Units`, so loops have to check `IsActive`. `ParticleSystemClass` is an exception: `Delete_Me()` only marks it, and it disappears when its last particle is gone.

`Limbo()` removes an object from the map without deleting it, for example a passenger, and returns `false` if it wasn't on the map. `Unlimbo(coord)` puts it back and can fail. Objects in limbo are in the lists too. A loop that is only meant for the map also has to check `IsInLimbo`.

`IsActive`, `IsInLimbo` and `Strength` are independent of each other. A living unit can be in limbo, and one with a `Strength` of 0 can be on the map.

## Runtime objects

These are the classes for everything on the map. `+` shows additional base classes:

```text
AbstractClass
  ObjectClass                     position, strength, tag
    MissionClass                  missions
      RadioClass                  contact with one other object
        TechnoClass               owner, weapons, target, cargo
                                  + FlasherClass, StageClass
          BuildingClass
          FootClass               movement
            AircraftClass         + IFlyControl
            InfantryClass
            UnitClass             vehicles
    AnimClass
    BuildingLightClass
    BulletClass
    IsometricTileClass
    OverlayClass
    ParticleClass
    ParticleSystemClass
    SmudgeClass
    TerrainClass                  + StageClass
    VeinholeMonsterClass
    VoxelAnimClass                + BounceClass
    WaveClass
```

These derive directly from `AbstractClass`. They are neither objects on the map nor types:

```text
AlphaShapeClass       HouseClass          TActionClass     TriggerClass
CellClass             LightSourceClass    TEventClass      TubeClass
EMPulseClass          ScriptClass         TagClass         WaypointPathClass
FactoryClass          SuperClass          TeamClass
FoggedObjectClass
```

`FactoryClass` also has `StageClass` as a private base. `Tactical`, the view of the map, only derives from `IPersistent`: it is saved, but has no RTTI, ID or checksum. [Locomotors](/internals/locomotion/) have their own base class.

`Logic` calls `AI()` once per frame for the objects that are entered in it. `ObjectClass::Unlimbo` enters an object if its type has `IsSentient`. `BuildingLightClass` and `WaveClass` have no type and enter themselves.

## Types

A type has the data that all objects with the same INI section share. Types don't derive from `ObjectClass`:

```text
AbstractClass
  AbstractTypeClass               IniName, GivenName
    ObjectTypeClass
      TechnoTypeClass
        AircraftTypeClass
        BuildingTypeClass
        InfantryTypeClass
        UnitTypeClass
      AnimTypeClass
      BulletTypeClass
      IsometricTileTypeClass
      OverlayTypeClass
      ParticleSystemTypeClass
      ParticleTypeClass
      SmudgeTypeClass
      TerrainTypeClass
      VoxelAnimTypeClass
    AITriggerTypeClass
    ArmorTypeClass
    HouseTypeClass
    ScriptTypeClass
    SideClass
    SuperWeaponTypeClass
    TagTypeClass
    TaskForceClass
    TeamTypeClass
    TiberiumClass
    TriggerTypeClass
    WarheadTypeClass
    WeaponTypeClass
```

A new type should only derive from `ObjectTypeClass` if it describes something on the map. `CampaignClass` isn't in this tree: it has no base class, and a separate `IniName` and `Read_INI`.

### Names

`IniName` can have up to 24 bytes, and `GivenName` up to 48. Longer names are cut off. `GivenName` is the same as `IniName` until `AbstractTypeClass::Read_INI` reads `Name=`. A type that is created without a name gets its address in hexadecimal digits as its name.

All types are in `AbstractTypes`, and those that derive from `ObjectTypeClass` also in `ObjectTypes`. Their constructors and destructors take care of that. `ObjectTypeClass::From_Name` ignores case and returns the first type with this name, regardless of its class, or null. An aircraft and a vehicle can have the same name, so search in the class if it is known, for example with `UnitTypeClass::From_Name`. This one returns the position in the list instead of a pointer, or `UNIT_NONE`.

### INI read order

Each `Read_INI` calls the version of its base class before it reads its own settings. If the section doesn't exist, that one returns `false`, and the other settings aren't read either. So a key only works for the types whose `Read_INI` gets to the class that reads it.

`AITriggerTypeClass`, `SideClass`, `TagTypeClass`, `TriggerTypeClass`, `WarheadTypeClass` and `WeaponTypeClass` don't call `AbstractTypeClass::Read_INI`, so `Name=` has no effect for them. `IsometricTileTypeClass` has no version for itself, and the game never calls it: tiles come from the [theater control file](/formats/theater-control/).

Tags, triggers and AI triggers have no sections. Each of them is a line in `[Tags]`, `[Triggers]` or `[AITriggerTypes]`, and its key is the name of the type.

## Identifiers

| Identifier | What it stands for | Function |
| --- | --- | --- |
| RTTI | The class | `Fetch_RTTI()`, `What_Am_I()` |
| ID | One object | `Fetch_ID()` |
| Heap ID | Position in the list of the class | `Fetch_Heap_ID()` |
| Class ID | The class in a saved game, 16 bytes | `Class_ID()` |
| INI name | One type | `Name()` |

### RTTI

Only concrete classes have an RTTI. There is none for `ObjectClass` or `TechnoClass`, and `Fetch_RTTI()` must not be called in the constructor or destructor of a base class.

The numbers are part of saved games. Add new ones only at the end, and never remove one. `RTTI_NEURON` has no class anymore, but the numbers after it depend on it.

### IDs

The ID is -1 until the constructor calls `Create_ID()`, which takes the next number of the match. Without a scenario, it is 0. It is saved, and it is part of the [sync checksum](/internals/class-hierarchy/#sync-checksum).

All classes share one counter. **In a network game, all computers have to create the objects that take an ID in the same order.** An object that only exists on one computer, such as an effect for the local player, must not take one.

These classes don't take an ID, so their -1 can't tell two objects apart: `AITriggerTypeClass`, `AlphaShapeClass`, `BuildingLightClass`, `FoggedObjectClass`, `IsometricTileClass`, `IsometricTileTypeClass`, `LightSourceClass`, `ParticleTypeClass`, `ScriptClass`, `ScriptTypeClass`, `TActionClass`, `TEventClass`, `TagClass`, `TagTypeClass`, `TaskForceClass`, `TeamClass`, `TeamTypeClass`, `TiberiumClass`, `TriggerClass`, `TriggerTypeClass` and `WaypointPathClass`.

Orders in a network game send the ID of their target, and `TargetTracker` (`code/target.cpp`) finds the object. Only aircraft, buildings, infantry, vehicles, `TerrainClass` and `VeinholeMonsterClass` are in it. Cells are sent as coordinates. A new class that players can target has to add itself in the constructor and after loading in `Post_Load`, and remove itself in the destructor. It also has to remove itself in `Load`, before the ID from the save replaces the one from the constructor. `UnitClass` is an example.

### Heap IDs

`Fetch_Heap_ID()` only works for these classes. For all others, such as `WeaponTypeClass`, `WarheadTypeClass`, `BulletTypeClass` and `OverlayTypeClass`, it always returns 0:

- `AircraftTypeClass`, `AnimTypeClass`, `BuildingTypeClass`, `HouseTypeClass`, `InfantryTypeClass`, `IsometricTileTypeClass`, `ScriptTypeClass`, `SmudgeTypeClass`, `SuperWeaponTypeClass`, `TagTypeClass`, `TeamTypeClass`, `TerrainTypeClass`, `TriggerTypeClass`, `UnitTypeClass`
- `HouseClass`, `TActionClass`, `TEventClass`, `TiberiumClass`

## Creating objects

`Class_Of()` returns the type of an object. It is null for `BuildingLightClass` and `WaveClass`, and `Rule->VeinholeTypeClass` for `VeinholeMonsterClass`. For a `TechnoClass`, `Techno_Type_Class()` returns the same type as a `TechnoTypeClass`.

An `ObjectTypeClass` can create its objects in two ways:

| Type of | `Create_One_Of(house)` | `Create_And_Place(cell, house)` |
| --- | --- | --- |
| Building, vehicle | An object in limbo | Result of `Unlimbo` |
| Infantry | An object in limbo | Result of `Unlimbo`, or `false` without a free spot in the cell |
| Aircraft | An object in limbo | Always `false` |
| Terrain object, overlay, smudge, tile | An object in limbo | Always `true`, even if it couldn't be placed |
| Animation, bullet, particle, particle system, voxel animation | Null | Always `false` |

After `Create_One_Of`, the caller places the object with `Unlimbo`. If that fails, a building or a unit still exists, and the caller has to delete it. Overlays, smudges and tiles become part of the map and remove themselves when they are placed, so their pointer must not be used after that. A tile is also deleted if it couldn't be placed. Walls and building upgrades also remove themselves after they are placed.

If `Create_And_Place` returns `false` because `Unlimbo` failed, the building or unit isn't deleted, and the caller gets no pointer to it. Infantry without a free spot is deleted. Use `Create_One_Of` and `Unlimbo` if the placement can fail.
