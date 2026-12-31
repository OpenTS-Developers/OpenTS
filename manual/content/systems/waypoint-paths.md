---
title: Waypoint paths
summary: "How players plan routes with several stops, loop or change them, and send units along them or on patrol."
category: interface-controls
keys:
  - MaxWaypointPathLength
  - WaypointAnimationSpeed
related:
  - type: command
    id: WaypointMode
  - type: command
    id: DeleteWaypoint
  - type: system
    id: action-lines
  - type: system
    id: sidebar
---

A waypoint path is a route with several stops that a player plans during the game. Units on the path go from one waypoint to the next. These waypoints have nothing to do with the [waypoints of a map](/systems/mission-settings/#waypoints), which triggers and teams use.

## Waypoint paths

Each player can have up to 12 waypoint paths at the same time. You can change how long they can be and how fast their markers are animated:

```ini title="rules.ini"
[General]
MaxWaypointPathLength=15   ; integer, 1 to 128, waypoints in each path

[AudioVisual]
WaypointAnimationSpeed=12  ; integer, ticks of 16 ms, higher is slower
```

Players always see all of their paths on the battlefield, and the lines of the one that is selected move. Nobody else can see them, not even allies. Each path has its own color. Its waypoints are numbered from `0` and lines connect them.

## Creating a path

1. Start waypoint mode with the [Waypoint Mode](/commands/waypointmode/) hotkey or the waypoint button on the [sidebar](/systems/sidebar/). This always starts a new path.
2. Click on the map to place the waypoints, one after the other. Each cell only has room for one, even if the paths are different.
3. Right-click to finish, or use the hotkey or button again. Waypoint mode also ends when the path has the maximum number of waypoints.

To continue a path later, click on one of its free waypoints with nothing selected. New waypoints are always added at the end of the path, not in the middle.

If waypoint mode doesn't start, all 12 paths may be in use. Continue one of them, or [delete](/systems/waypoint-paths/#changing-a-path) one. It also doesn't start while you are placing a building.

## Loops

To make a loop, click on an earlier waypoint of the path while you are still in waypoint mode. It doesn't have to be the first one. After the last waypoint, units go back to this one and repeat the part in between.

Close the loop before the path has the maximum number of waypoints, because a full path can't be looped. You also can't add waypoints to a loop. Delete its last waypoint to open it again.

## Changing a path

To move a waypoint, hold Shift and click on it in waypoint mode, then click on its new place. A right click instead puts it back and ends waypoint mode.

The [Delete Waypoint](/commands/deletewaypoint/) hotkey, which is always on the Delete key, removes the last waypoint of a path. In waypoint mode, this is the path that you are working on. Otherwise, it is the path of the waypoint under the cursor, as long as nothing else can be selected there.

- **To delete a waypoint in the middle,** pick it up with Shift and a click, then press Delete.
- **To delete the whole path,** press Delete until no waypoint is left.

Units that are already on the path follow the changes. If their next waypoint is deleted, they go to the one after it.

## Following a path

Select vehicles, infantry or aircraft and click on a waypoint that has none of your own units or buildings on it. They go there first, then to the waypoints after it. At the end of the path they stop, but on a loop they normally continue until they get another order. The [Stop hotkey](/commands/stopobject/) or an order to a place without a waypoint takes them off the path.

A waypoint doesn't store an order. What units do there depends on what is on it when they set out for it. After the first waypoint, they normally do this:

| On the waypoint | What units do before they go on |
| --- | --- |
| Nothing | Move there |
| Enemy or neutral unit or building | Attack it until it is destroyed. Engineers enter buildings, normally to [capture](/systems/capture/) them |
| [Service depot](/systems/repair/#service-depots), their owner's or an ally's | Damaged vehicles and aircraft are repaired |
| [Landing pad](/systems/aircraft-operations/#landing-pads), their owner's or an ally's | Aircraft without full ammo reload |
| Transport, their owner's or an ally's | Move next to it, but don't get in |

If the player holds Ctrl for a forced attack, this only applies to the waypoint that was clicked.

Paths aren't made for harvesters, which can drive on without collecting anything.

A player with [shared control](/systems/chat/#shared-control) can also send the ally's units along a path.

## Patrols

Units that follow a path don't look for enemies on the way. To send them on patrol instead, hold Ctrl and Alt and click on a waypoint that has no unit or building on it. They then attack enemies near them, and afterward continue on the path.

This works for units with a weapon, and for engineers, which look for buildings. Units look for [targets](/systems/target-selection/) up to about twice their [`GuardRange`](/keys/guardrange/) away, or twice their weapon's range if `GuardRange` isn't set. This is always 7 to 16 cells. Units with `NoAutoFire=yes` and vehicles with `DeployToFire=yes` don't look for targets on patrol either.

Patrols work best on a loop. At the end of any other path, order armed units to [guard](/commands/guardobject/), because they may no longer look for enemies.
