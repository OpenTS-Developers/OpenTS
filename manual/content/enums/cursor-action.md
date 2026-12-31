---
enum_id: ActionType
slug: cursor-action
title: Cursor action
summary: Types of clicks on the map and their cursors, for choosing the target of a superweapon.
representation: token
bindings:
  key_value_types: [actiontype]
  scripting_parameter_types: []
source_files: [code/action.hh, code/ccini.cpp]
values:
  - { constant: ACTION_NONE, value: 0, input: "None", meaning: "No target. The superweapon is used as soon as the player clicks its cameo." }
  - { constant: ACTION_MOVE, value: 1, input: "Move", meaning: "Move there." }
  - { constant: ACTION_NOMOVE, value: 2, input: "NoMove", meaning: "The unit can't move there." }
  - { constant: ACTION_ENTER, value: 3, input: "Enter", meaning: "Enter the transport or building." }
  - { constant: ACTION_SELF, value: 4, input: "Self", meaning: "Deploy, or let the passengers out." }
  - { constant: ACTION_ATTACK, value: 5, input: "Attack", meaning: "Attack the target." }
  - { constant: ACTION_HARVEST, value: 6, input: "Harvest", meaning: "Harvest there." }
  - { constant: ACTION_SELECT, value: 7, input: "Select", meaning: "Select a unit or building." }
  - { constant: ACTION_TOGGLE_SELECT, value: 8, input: "ToggleSelect", meaning: "Add a unit to the selection or remove it." }
  - { constant: ACTION_CAPTURE, value: 9, input: "Capture", meaning: "Capture the building or vehicle." }
  - { constant: ACTION_REPAIR, value: 10, input: "Repair", meaning: "Repair the building." }
  - { constant: ACTION_SELL, value: 11, input: "Sell", meaning: "Sell the building or wall." }
  - { constant: ACTION_SELL_UNIT, value: 12, input: "SellUnit", meaning: "Sell the vehicle or aircraft." }
  - { constant: ACTION_NO_SELL, value: 13, input: "NoSell", meaning: "This can't be sold." }
  - { constant: ACTION_NO_REPAIR, value: 14, input: "NoRepair", meaning: "This can't be repaired." }
  - { constant: ACTION_SABOTAGE, value: 15, input: "Sabotage", meaning: "Blow up the target with C4." }
  - { constant: ACTION_TOTE, value: 16, input: "Tote", meaning: "Pick up the vehicle with a carryall." }
  - { constant: ACTION_PARA_INFANTRY, value: 17, input: "DontUse2", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_PARA_SABOTEUR, value: 18, input: "DontUse3", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_NUKE_BOMB, value: 19, input: "Nuke", meaning: "Target for a missile, for `Type=MultiMissile`." }
  - { constant: ACTION_AIR_STRIKE, value: 20, input: "DontUse4", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_CHRONOSPHERE, value: 21, input: "DontUse5", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_CHRONO2, value: 22, input: "DontUse6", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_IRON_CURTAIN, value: 23, input: "DontUse7", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_SPY_MISSION, value: 24, input: "DontUse8", meaning: "Not used by any order. The cursor is the normal arrow.", note: "Free for any superweapon." }
  - { constant: ACTION_GUARD_AREA, value: 25, input: "GuardArea", meaning: "Guard the area or the unit." }
  - { constant: ACTION_HEAL, value: 26, input: "Heal", meaning: "Heal the infantry." }
  - { constant: ACTION_DAMAGE, value: 27, input: "Damage", meaning: "Damage the building with an engineer. The cursor is the normal arrow." }
  - { constant: ACTION_GREPAIR, value: 28, input: "GRepair", meaning: "Repair the unit, building or bridge, for example with an engineer." }
  - { constant: ACTION_NO_DEPLOY, value: 29, input: "NoDeploy", meaning: "The unit can't deploy here." }
  - { constant: ACTION_NO_ENTER, value: 30, input: "NoEnter", meaning: "The unit can't enter." }
  - { constant: ACTION_NO_GREPAIR, value: 31, input: "NoGRepair", meaning: "The building or bridge can't be repaired, or isn't damaged." }
  - { constant: ACTION_TOGGLE_POWER, value: 32, input: "TogglePower", meaning: "Switch the building on or off." }
  - { constant: ACTION_NO_TOGGLE_POWER, value: 33, input: "NoTogglePower", meaning: "This can't be switched off." }
  - { constant: ACTION_ENTER_TUNNEL, value: 34, input: "EnterTunnel", meaning: "Enter the tunnel." }
  - { constant: ACTION_NO_ENTER_TUNNEL, value: 35, input: "NoEnterTunnel", meaning: "The unit can't enter the tunnel." }
  - { constant: ACTION_EMPULSE, value: 36, input: "EMPulse", meaning: "Target for the EMP cannon, for `Type=EMPulse`." }
  - { constant: ACTION_ION_CANNON, value: 37, input: "IonCannon", meaning: "Target for the ion cannon, for `Type=IonCannon`." }
  - { constant: ACTION_EMPULSE_RANGE, value: 38, input: "EMPulseRange", meaning: "No EMP cannon can hit this target. The game shows this cursor automatically for `Type=EMPulse`." }
  - { constant: ACTION_CHEM_BOMB, value: 39, input: "ChemBomb", meaning: "Target for a chemical missile, for `Type=ChemMissile`." }
  - { constant: ACTION_PLACE_WAYPOINT, value: 40, input: "PlaceWaypoint", meaning: "Place a waypoint." }
  - { constant: ACTION_NO_PLACE_WAYPOINT, value: 41, input: "NoPlaceWaypoint", meaning: "A waypoint can't be placed here." }
  - { constant: ACTION_ENTER_WAYPOINT_MODE, value: 42, input: "EnterWaypointMode", meaning: "Turn on Waypoint Mode." }
  - { constant: ACTION_FOLLOW_WAYPOINT, value: 43, input: "FollowWaypoint", meaning: "Move along the waypoints." }
  - { constant: ACTION_SELECT_WAYPOINT, value: 44, input: "SelectWaypoint", meaning: "Select a waypoint, or start to drag it." }
  - { constant: ACTION_LOOP_WAYPOINT_PATH, value: 45, input: "LoopWaypointPath", meaning: "Connect the path to this waypoint to make the path a loop." }
  - { constant: ACTION_DRAG_WAYPOINT, value: 46, input: "DragWaypoint", meaning: "Drag a waypoint." }
  - { constant: ACTION_ATTACK_WAYPOINT, value: 47, input: "AttackWaypoint", meaning: "Attack or harvest at a waypoint." }
  - { constant: ACTION_ENTER_WAYPOINT, value: 48, input: "EnterWaypoint", meaning: "Enter or capture something at a waypoint." }
  - { constant: ACTION_PATROL_WAYPOINT, value: 49, input: "PatrolWaypoint", meaning: "Patrol along the waypoints." }
  - { constant: ACTION_DROP_POD, value: 50, input: "DropPod", meaning: "Target for drop pods, for `Type=DropPod`. The cursor is the same as for `IonCannon`." }
  - { constant: ACTION_RALLY_TO_POINT, value: 51, input: "Rally To Point", meaning: "Set the rally point." }
  - { constant: ACTION_ATTACK_SUPPORT, value: 52, input: "Attack Support", meaning: "Guard, for units that can't attack the target." }
---

A superweapon uses one of these names as its [`Action`](/keys/action/#scope-superweapontype). It determines the cursor while the player chooses a target. These are the ones to choose from:

- `None` for a superweapon without a target
- `Nuke`, `ChemBomb`, `EMPulse`, `IonCannon` or `DropPod`, which have a fitting cursor
- one of the `DontUse` actions, if the fitting one is already used by another superweapon

A superweapon with [`Type=EMPulse`](/keys/type/#scope-superweapontype) always uses `EMPulse`, or `EMPulseRange` over a target out of range.

All other cursor actions belong to normal orders. If a superweapon has one of them, a click can give the order too.
