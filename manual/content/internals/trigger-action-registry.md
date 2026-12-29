---
title: Trigger action registry
summary: Adding a trigger action to the engine, and what its handler can rely on
category: data-scripting
source_files:
  - code/taction.hh
  - code/taction.h
  - code/taction.cpp
  - code/need.hh
  - code/trigger.cpp
  - code/trigtype.cpp
related:
  - type: system
    id: trigger-springing
---

A trigger action is a number, a handler in the C++ code, and an entry in the manual. With these, a map can use the new action in its [`[Actions]` lines](/formats/scenario-triggers/#actions).

## New actions

`Create Autosave` and `Delete Attached Objects` at the end of `code/taction.cpp` are short examples. A new action needs these additions:

1. A number in `TActionType` (`code/taction.hh`), directly before `TACTION_COUNT`.
2. A handler with the name `TAction_<NAME>`, declared in the private part of `TActionClass` (`code/taction.h`) and written in `code/taction.cpp`.
3. A line `INVOKE(<NAME>);` in `TActionClass::operator()`. Without it, the action does nothing.
4. The name and description at the same position in `_ActionText`, and the kind of its value in `Action_Needs`. If no `NeedType` fits, add one at the end of `code/need.hh`, and a line for it in the test of step 6.
5. A case in `Attaches_To`, if the action affects the objects that its trigger is attached to.
6. A line with the number in `tests/actionids/actionidstest.cpp`.
7. In the manual, the page `manual/content/scripting/actions/<number>.md`, an address in `manual/data/scripting-route-aliases.yaml`, and a change record. A new `NeedType` also has to be added to `NEED_PARAMETERS` in `manual/tools/scripting_engine.py`. [`manual/AUTHORING.md`](https://github.com/OpenTS-Developers/OpenTS/blob/main/manual/AUTHORING.md) has the commands.
8. A new [save version](/internals/class-hierarchy/#save-version), if the action changes the game for all players or if `TActionClass` has new members. If it changes the game, also check whether `OPENTS` in `code/ipxgconn.h` has been raised since the last release. Otherwise, an older version can join the same network game and ignore the action.

The handler for a number `TACTION_HEAL_ALL` could look like this. It repairs all units and buildings of the trigger's house that are on the map and haven't been destroyed:

```cpp
bool TActionClass::TAction_HEAL_ALL(HouseClass * house, ObjectClass *,
	TriggerClass *, Cell const &)
{
	for (int index = 0; index < Technos.Count(); index++) {
		TechnoClass * techno = Technos[index];
		if (!techno->IsActive || techno->IsInLimbo || techno->House != house) {
			continue;
		}
		if (techno->Strength > 0) {
			techno->Strength = techno->TClass->MaxStrength;
		}
	}
	return(true);
}
```

`_ActionText`, `Action_Needs` and `Attaches_To` have no effect on how an action works in the game. `Action_Needs` is also used when the game writes a map.

## Numbers

Maps and saved games contain the number of an action. Never change, remove or reuse one. The numbers up to 105 (`TACTION_TALK_BUBBLE`) are from the original game with Firestorm, and the ones from 106 on are from OpenTS. `tests/actionids` doesn't compile if one of the numbers from 105 on has changed.

A map with an unknown number still loads, but the action does nothing. This also happens in an older version of OpenTS that doesn't know the action yet.

## Fields

`TActionClass::Read_INI` reads the eight fields of every action in the same way, so a new action needs no code for that. The handler finds them in these members:

| Field | Member |
| --- | --- |
| Action | `Action` |
| Kind of value | None. It selects the member for the next field |
| Value | `Data` with kind 0, `Team` with 1 or 4, `Trigger` with 2, `Tag` with 3 |
| Extra 1 to 4 | `TriggerRect.X`, `TriggerRect.Y`, `TriggerRect.Width`, `TriggerRect.Height` |
| Waypoint | `EffectLocation`. With kind 4, it is a number in `Data.Value` |

- The four extra fields can have any meaning, not only a rectangle. Use them if an action needs more than one number.
- The number of the waypoint is in `EffectLocation`, except with kind 4, where the last field is a number in `Data.Value`. `Waypoint_As_Coord()` uses `Data.Value`, so it only works for the older actions with the waypoint in the value field.
- `Team`, `Trigger` and `Tag` can be null, for example with `-1` or `none`. An ID with one or two characters is read as a number, the position in the list. An unknown ID with three or more characters normally creates an empty type with this name.

`Data` is a union of numbers with names such as `Data.House` and `Data.Bool`. A new member for it must not be a pointer or larger than `Data.Value`: saved games contain the union as a block, and the sync checksum only has `Data.Value`.

## Execution

A trigger runs its actions in the order of the line, all in the same frame. It runs none of them if it is disabled, about to be deleted, or has no house. `TriggerClass::Spring` calls the actions, and `TActionClass::operator()` selects the handler.

### Arguments

| Argument | Contents |
| --- | --- |
| `house` | The house of the trigger, never null |
| `object` | The object that set off the trigger, or null |
| `trig` | The trigger |
| `cell` | The cell that set off the trigger, or `CELL_NONE` |

`object` is null if nothing on the map set off the trigger, for example with a [time event](/systems/trigger-springing/#time) or [Force Trigger](/mapping/actions/taction-force-trigger/), or if an earlier action has deleted it. Handlers always have to check it.

### Result

The `bool` that a handler returns has no effect. The next actions run anyway, and whether the trigger can run again doesn't depend on it, but on its [persistence](/systems/trigger-springing/#persistence). [Force Trigger](/mapping/actions/taction-force-trigger/) ignores the persistence.

### Houses

`House_From_HousesType(Data.House)` returns the house for a number in a map, either of a country or of a start position. It returns null if nobody plays the country or uses the start position, so check the result. Observers are never returned, and passive houses aren't returned for a start position.

Several players can have the same country, and the function only returns the first of them. For an action that affects all of them, go through `Houses` and use `House_Matches(house, Data.House)`. This also returns `true` for observers with this country, so leave them out if necessary.

## Network games

The handler runs on all computers in the same frame, and has to change the game in the same way on each of them:

- Only sounds, messages, the view and the player's own victory or defeat may depend on `PlayerPtr`.
- Actions that change the shroud have to do it for every house with a player, not only for the local one. [Reveal all map](/mapping/actions/taction-reveal-all/) and [Reshroud Map](/mapping/actions/taction-reshroud/) are examples. They leave out houses without a player. Reveal all map also leaves out houses that already see everything, and Reshroud Map leaves out observers.
- Random numbers that affect the game have to come from `Scen->RandomNumber` or `Random_Pick`, which are the same on all computers.

## Deleted objects

Use `Delete_Me()` to remove an object. It is only [deleted at the end of the frame](/internals/class-hierarchy/#deleting-objects), so a loop over `Technos` or `Feet` can go on after it. The loop has to check `IsActive`, because earlier actions may have deleted some of the objects. `Feet` has infantry, vehicles and aircraft, and `Technos` also has buildings.

## Autosaves

To save the game, call `SaveManager.Autosave.Arm()`. Never save directly in a handler. The autosave is made at the end of the frame, when the deleted objects are gone, and the time until the next one starts again.

In multiplayer, the request can be lost: if the players load a saved game before the autosave is made, it isn't made anymore. After a player has left the match, the game doesn't save at all.

## Alliances

`Make_Ally` and `Make_Enemy` normally act like an order from a player. Between `ScenarioInit++` and `ScenarioInit--`, they act like the setup at the start of a map:

| | Normal | With `ScenarioInit` |
| --- | --- | --- |
| Limits for `Make_Ally` | Not for a defeated house, not with an observer, and not if there is only one enemy left | None of these |
| Messages | In multiplayer, if the house belongs to a player and the other one isn't passive. EVA only speaks for the local player | None |
| Attacks on a new ally by units of the house | Are stopped | Go on |
| AI houses | With [`Paranoid=yes`](/keys/paranoid/), AI houses turn against the players when a player makes an ally that isn't passive | Don't react |
| Vision of a new ally | Is shared immediately with [`AllyReveal=yes`](/keys/allyreveal/) | Is shared the next time each unit looks around |
| `Control.Allies`, the alliances from the map | Isn't changed | Is updated |

`Make_Ally` never does anything if the house already considers the other one an ally. When it succeeds, it always clears the anger against the new ally, and the house's `Enemy` if it was the new ally.

Alliances have two directions. `A->Make_Ally(B)` only changes how A treats B. `A->Make_Enemy(B)` ends both directions if A considers B an ally. If only B considers A one, that alliance goes on. Call it for both houses to be sure, as [Make Enemy](/mapping/actions/taction-make-enemy/) does. Outside the campaign, `Make_Enemy` has no effect if one of the two houses is passive.
