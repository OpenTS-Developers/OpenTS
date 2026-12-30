---
title: Selection
summary: "How players select units and buildings, how control groups work, and how to change the pips, health bars and group numbers of selected units."
category: interface-controls
keys:
  - Selectable
  - PipScale
  - MaxPips
  - UnitHealthBarPos
  - InfantryHealthBarPos
  - UnitGroupNumberOffset
  - UnitWithPipGroupNumberOffset
  - InfantryGroupNumberOffset
  - InfantryWithPipGroupNumberOffset
  - AircraftGroupNumberOffset
  - AircraftWithPipGroupNumberOffset
  - BuildingGroupNumberOffset
  - BuildingWithPipGroupNumberOffset
---

Players select units and buildings with the mouse or with hotkeys. They can also select other players' units and buildings, but only give orders to their own. If an ally has granted them [shared control](/systems/chat/#shared-control), the units and buildings of this ally can be selected and given orders like their own.

## Selecting

By default, all units and buildings can be selected:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Selectable=yes          ; boolean
```

- **Click:** selects one unit or building and deselects everything else. While the player has armed units selected, a click on an enemy is normally an attack order, so they have to deselect these units first to select the enemy.
- **Shift and click:** adds one of the player's own units or buildings to the selection. If it is already selected together with others, it is removed from the selection.
- **Selection box:** hold the left mouse button and drag to select all of your own units in the box. With Shift, this adds them to the selection.
- **Right click:** normally deselects everything.

Units and buildings that the player can't command can only be selected one at a time, and not together with others.

A double click works like two single clicks: the first one selects the unit, and the second one makes it deploy or unload, for example. To select all units of the same type in the view, use the hotkey [Select Same Type](/commands/selecttype/). Pressed twice quickly, it selects those on the whole map.

Some aircraft that arrive as [reinforcements](/systems/aircraft-operations/#reinforcement-aircraft) can't be selected by their owner, even with `Selectable=yes`.

### Selection box

A unit is selected if the middle of its picture is in the box. The box ignores most buildings. It only selects those that can turn back into a vehicle ([`UndeploysInto`](/keys/undeploysinto/)), but not if they have [`ConstructionYard=yes`](/keys/constructionyard/) or [`IsMobileWar=yes`](/keys/ismobilewar/).

Players can't draw a box in repair, sell, power or waypoint mode, or while they place a building or choose the target of a superweapon.

## Control groups

Players can put their own units and buildings into ten groups, `1` to `9` and `0`. Each unit can only be in one group at a time. Each group has these hotkeys:

| Hotkey | What it does |
| --- | --- |
| [Create Team](/commands/teamcreate-1/) | Makes the current selection the group. Units that were in the group before and aren't selected are removed from it |
| [Select Team](/commands/teamselect-1/) | Selects the group. Pressed twice quickly, it also moves the view there |
| [Add Select Team](/commands/teamaddselect-1/) | Adds the group to the current selection |
| [Add To Team](/commands/teamaddto-1/) | Adds the current selection to the group and selects the whole group |
| [Center Team](/commands/teamcenter-1/) | Selects the group and moves the view there |

These groups have nothing to do with the [`Group`](/keys/group/) of teams and of units in a map.

## Marks

Which marks a player sees depends on the owner of the unit or building:

| Mark | Own and allied | Enemy | Visible without selecting |
| --- | --- | --- | --- |
| Selection brackets | Yes | Yes | No |
| [Health bar](/systems/band-selection/#health-bars) | Yes | Yes | Under the mouse pointer |
| [Pips](/systems/band-selection/#pips) | Yes | Only buildings that the player's spy has entered | No |
| [Group number](/systems/band-selection/#group-numbers) | Only in the player's own groups | No | No |
| [Rank symbol](/systems/veterancy/#rank-symbols) | Yes | Only buildings that the player's spy has entered | Yes |
| Cross of infantry with a [healing weapon](/systems/repair/#healing-weapons) | Yes | No | Yes |

[Observers](/systems/observers/) see the marks of all players as if they were allies, but not their group numbers.

## Health bars

You can move the health bars of units:

```ini title="ui.ini"
[Ingame]
InfantryHealthBarPos=-5,-24     ; X,Y, pixels
UnitHealthBarPos=-15,-25        ; X,Y, pixels, for vehicles and aircraft
```

The position is where the left end of the bar is, counted from the middle of the unit. A higher `X` moves the bar to the right, and a higher `Y` moves it down.

These settings don't move the frame around the bar, because it is part of the selection brackets in `SELECT.SHP`. If you move the bar, change this [picture](/systems/band-selection/#pictures) too. A full bar consists of 8 marks for infantry and 17 for vehicles and aircraft, each two pixels to the right of the last.

The health bar of a building is always at the upper left edge of its selection brackets. This is also the case for vehicles with [`IsCoreDefender=yes`](/keys/iscoredefender/#scope-unittype).

All health bars turn from green to yellow at [`ConditionYellow`](/keys/conditionyellow/) and to red at [`ConditionRed`](/keys/conditionred/), which has to be lower.

## Pips

Pips are the small marks below a selected unit or building. They can show its ammo, Tiberium, passengers or charge:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
PipScale=none           ; PipScaleType, what the pips show
MaxPips=                ; integer, number of pips, default depends on PipScale
```

Each [value of `PipScale`](/reference/enums/pip-scale/) needs another setting that says when the pips are full, such as `Storage` for `Tiberium`. If this is more than the number of pips, one pip stands for more than one shot or unit of Tiberium.

On transports, the pips show the [passengers](/systems/transports/#passenger-pips).

## Group numbers

The player's own units and buildings show the number of their [control group](/systems/band-selection/#control-groups) while they are selected. You can move this number:

```ini title="ui.ini"
[Pips]
UnitGroupNumberOffset=-4,-4             ; X,Y, pixels, vehicles
UnitWithPipGroupNumberOffset=-4,-8      ; X,Y, pixels
InfantryGroupNumberOffset=-4,-4         ; X,Y, pixels
InfantryWithPipGroupNumberOffset=-4,-8  ; X,Y, pixels
AircraftGroupNumberOffset=-4,-4         ; X,Y, pixels
AircraftWithPipGroupNumberOffset=-4,-8  ; X,Y, pixels
BuildingGroupNumberOffset=-4,-4         ; X,Y, pixels
BuildingWithPipGroupNumberOffset=-4,-8  ; X,Y, pixels
```

The settings with `WithPip` are for types that can have [pips](/systems/band-selection/#pips), even while all of these are empty.

A higher `X` moves the number to the right, and a higher `Y` moves it down. The position is counted from a point at the lower left of a unit, or from the left corner of a building's foundation.

## Pictures

You can change the pictures of the marks in these files. The frames are counted from `0`:

| File | Frame | What it is for |
| --- | --- | --- |
| `SELECT.SHP` | `2` | Selection brackets of infantry |
| `SELECT.SHP` | `3` | Selection brackets of vehicles and aircraft |
| `SELECT.SHP` | `6` | Selection brackets of infantry with more armor, firepower or speed from a [crate](/systems/crates/) |
| `SELECT.SHP` | `7` | Selection brackets of vehicles and aircraft with more armor, firepower or speed from a crate |
| `SELECT.SHP` | `11` | Selection brackets of vehicles and aircraft with a [limpet mine](/systems/deploying/#limpet-drones) |
| `SELECT.SHP` | `15` | Selection brackets of vehicles and aircraft with both a limpet mine and a crate bonus |
| `PIPS2.SHP` | `0` to `5` | Pips of units, in the order of the [pip colors](/reference/enums/pip-color/) |
| `PIPS2.SHP` | `6` | Ammo pip of units and buildings |
| `PIPS.SHP` | `0` to `5` | Pips and health bars of buildings, in the order of the pip colors |
| `PIPS.SHP` | `6` | Cross of infantry with a healing weapon |
| `PIPS.SHP` | `7`, `8`, `12` | [Rank symbols](/systems/veterancy/#rank-symbols) |
| `PIPS.SHP` | `9`, `10`, `11` | Green, yellow and red health bar of units |

The selection brackets have the same size for all aircraft and for all vehicles without [`IsCoreDefender=yes`](/keys/iscoredefender/#scope-unittype). Buildings don't use a picture for them: the game draws lines that fit their [`Foundation`](/keys/foundation/#scope-buildingtype) and [`Height`](/keys/height/#scope-buildingtype).
