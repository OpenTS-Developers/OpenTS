---
format_id: scenario-triggers
title: Scenario trigger records
summary: "The lines for triggers, events, actions, tags, cell tags and variables in a map."
kind: file
source_files:
- code/trigtype.cpp
- code/tagtype.cpp
- code/tevent.cpp
- code/taction.cpp
- code/scenario.cpp
- code/display.cpp
- code/persist.hh
filenames:
- "<scenario>.INI"
- "*.MAP"
- "*.MPR"
related:
- type: format
  id: ini-syntax
- type: format
  id: scenario-objects
- type: system
  id: trigger-springing
---

A [trigger](/systems/trigger-springing/) has a line in three sections, `[Triggers]`, `[Events]` and `[Actions]`, all with the same ID. It also needs a tag in `[Tags]`, which [linked triggers](/systems/trigger-springing/#linked-triggers) share. The easiest way to write them is to use a map editor such as the [World-Altering Editor](https://github.com/CnCNet/WorldAlteringEditor).

:::danger
The number of events or actions at the start of a line has to be right, and each of them needs all its fields. If something is missing, the game crashes when it loads the map.
:::

## Example

This trigger from an original mission waits until local variable `23` is set, and then for a random time. It brings in a team and enables the next trigger:

```ini title="map file"
[Triggers]
0A8367A0=GDI,<none>,GDI reinforcements 1,0,1,1,1,0

[Events]
0A8367A0=2,36,0,23,51,0,50

[Actions]
0A8367A0=2,80,1,08B0D6D0,0,0,0,0,BF,53,2,0858F8A0,0,0,0,0,A

[Tags]
0A8366A0=0,GDI reinforcements 1,0A8367A0
```

- An ID can have up to 24 characters and no commas. Use at least 3, because actions don't recognize shorter ones as an ID. It can't be `none` or `<none>`.
- Don't leave a field empty. The game skips empty fields, so all the following ones would move up by one.

## Triggers

| Field | In the example | What to enter |
| --- | --- | --- |
| ID | `0A8367A0` | Any ID that no other trigger has |
| Owner | `GDI` | A house of the map, or `Spawn1` to `Spawn8` for a [starting position](/formats/scenario-objects/#spawn-houses) in multiplayer |
| Linked trigger | `<none>` | ID of a [linked trigger](/systems/trigger-springing/#linked-triggers), or `<none>`. It must not link back to this one, or the game hangs or crashes |
| Name | `GDI reinforcements 1` | Any text without commas, up to 48 characters. For the editor |
| Disabled | `0` | `0` if the trigger is enabled at the start, `1` if it is disabled |
| Easy | `1` | `1` if the trigger exists on easy, `0` if it is always off there |
| Normal | `1` | The same for normal |
| Hard | `1` | The same for hard |
| Transferable | `0` | `1` if infantry passes on the tag, otherwise `0` |

If the owner doesn't take part in the game, the trigger doesn't exist.

With Transferable, engineers, thieves and vehicle thieves pass on their tag to the building or vehicle that they take over. It replaces the tag there. The crew that gets out of a destroyed vehicle also receives the tag of the vehicle. If one of several linked triggers is transferable, this applies to the whole tag.

## Events

The line starts with the number of events, at most 32. Three fields follow for each event:

| Field | First event | Second event | What to enter |
| --- | --- | --- | --- |
| Event | `36` | `51` | Number of the [event](/mapping/events/), here [Local is set...](/mapping/events/tevent-local-set/) and [Random delay...](/mapping/events/tevent-random-time/) |
| Kind of value | `0` | `0` | `1` if the value is a TeamType, otherwise `0` |
| Value | `23` | `50` | What the event needs, such as a house, a number or a TeamType. Here a variable and a time in seconds. `0` if it needs nothing |

The page of each event says what to enter as its value. For a house, this is the position of its [country](/systems/countries/) in `[Houses]`, counted from `0`, or in multiplayer the [number of a starting position](/formats/scenario-objects/#numbers-in-triggers).

## Actions

The line starts with the number of actions. Eight fields follow for each action:

| Field | First action | Second action | What to enter |
| --- | --- | --- | --- |
| Action | `80` | `53` | Number of the [action](/mapping/actions/), here [Reinforcement (team) \[at waypoint\]...](/mapping/actions/taction-reinforcements-special/) and [Enable Trigger](/mapping/actions/taction-enable-trigger/) |
| Kind of value | `1` | `2` | What the value is, see the next table |
| Value | `08B0D6D0` | `0858F8A0` | What the action needs, here the ID of a TeamType and of a trigger. `0` if it needs nothing |
| Extra 1 to Extra 4 | `0,0,0,0` | `0,0,0,0` | Four numbers. `0` unless the page of the action says something else |
| Waypoint | `BF` | `A` | The waypoint in letters. `A` if the action needs none |

| Kind of value | The value is |
| --- | --- |
| `0` | A number, or nothing |
| `1` | A TeamType |
| `2` | A trigger |
| `3` | A tag |
| `4` | A TeamType, with a number instead of the waypoint in the last field, such as the time for [Flash Team...](/mapping/actions/taction-flash-team/) |

Always enter the ID of a TeamType, trigger or tag, because names don't work here. Check it carefully: with a wrong ID, the action usually does nothing, and reinforcements crash the game.

### Waypoints

Waypoints in the last field are written in letters:

| Letters | Waypoint |
| --- | --- |
| `A` to `Z` | `0` to `25` |
| `AA` to `AZ` | `26` to `51` |
| `BA` to `BZ` | `52` to `77` |
| `CA` to `ZZ` | `78` to `701` |
| `AAA` to `AVLG` | `702` to `32766` |

A label after `AVLG` or a label with a character other than a letter names no waypoint. A few actions, such as [Reveal around waypoint...](/mapping/actions/taction-reveal-some/), need the waypoint number in their value instead of a label in the last field.

## Tags

| Field | In the example | What to enter |
| --- | --- | --- |
| ID | `0A8366A0` | Any ID that no other tag has. Units, buildings, cells and TeamTypes with this tag use it |
| Persistence | `0` | `0` for volatile, `1` for semi-persistent, `2` for persistent, see [Persistence](/systems/trigger-springing/#persistence) |
| Name | `GDI reinforcements 1` | Any text without commas, up to 48 characters. For the editor |
| Trigger | `0A8367A0` | ID of the trigger |

## Cell tags

Each line puts a tag on one cell:

```ini title="map file"
[CellTags]
72067=08AD7540          ; the cell with X 67 and Y 72
```

The number in front is the cell, `X + 1000 × Y`. The map needs [`NewINIFormat=4`](/keys/newiniformat/) or higher for this. Otherwise it is `X + 128 × Y`. After the `=` comes the ID of the tag, not its name.

## Variables

Local [variables](/systems/trigger-springing/#variables) can have a name and a start value in the map:

```ini title="map file"
[VariableNames]
17=High Road,0          ; clear at the start
18=Team 2,1             ; set at the start
```

:::danger
Only use the numbers `0` to `49`, and names of 1 to 39 characters. Others can crash the game. Letters such as `é` or `Я` count twice.
:::

Variables without a line work too, and are clear at the start. The names are for the editor, because events and actions use the number.

The names of the global variables are in `[VariableNames]` of `rules.ini`, such as `5=Dam Destroyed`. They have no start value.
