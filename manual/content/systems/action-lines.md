---
title: Action lines
summary: When units show lines to their destinations and targets, what these lines look like, and how to give a vehicle a sighting laser.
category: rendering-presentation
keys:
  - UnitActionLines
  - AlwaysShowActionLines
  - MovementLineColor
  - MovementLineDashed
  - MovementLineDropShadow
  - MovementLineDropShadowColor
  - MovementLineThick
  - TargetLineColor
  - TargetLineDashed
  - TargetLineDropShadow
  - TargetLineDropShadowColor
  - TargetLineThick
  - ShowNavComQueueLines
  - NavComQueueLineColor
  - NavComQueueLineDashed
  - NavComQueueLineDropShadow
  - NavComQueueLineDropShadowColor
  - NavComQueueLineThick
  - TargetLaser
  - TargetLaserColor
  - TargetLaserDashed
  - TargetLaserDropShadow
  - TargetLaserDropShadowColor
  - TargetLaserThick
  - TargetLaserTime
related:
  - type: format
    id: ui-ini
  - type: system
    id: waypoint-paths
  - type: system
    id: target-selection
---

Lines on the battlefield show where the selected units are going and what they attack. When vehicles fire, they can also show a line called a sighting laser.

The look of these lines is set in [`ui.ini`](/formats/ui-ini/) and is the same for all units. If your mod doesn't have this file yet, create it. The small squares at both ends of each line can't be removed.

## Action lines

Selected vehicles, infantry and aircraft show a line to their destination and one to their target. A unit that is still on its way to its target has both. Buildings don't have these lines, even when they attack something.

```ini title="ui.ini"
[Ingame]
AlwaysShowActionLines=no  ; boolean, yes: for as long as the unit is selected
```

```ini title="sun.ini"
[Options]
UnitActionLines=yes     ; boolean, no turns off all action lines
```

The lines normally disappear 25 frames after the player has selected units with the mouse or a group hotkey, or given an order. They are also visible while the player holds `Q`, the key for [queued moves](/systems/action-lines/#queued-moves).

`UnitActionLines` is an option of each player. With `no`, `AlwaysShowActionLines` has no effect.

Players only see the action lines of units that they can command, not of enemy units.

## Movement lines

A straight line goes from a selected unit to its destination, even if the unit has to take a detour:

```ini title="ui.ini"
[Ingame]
MovementLineColor=0,170,0          ; RGB color
MovementLineDashed=no              ; boolean, yes: moving dashes
MovementLineThick=no               ; boolean, yes: 2 pixels thick instead of 1
MovementLineDropShadow=no          ; boolean, yes: shadow below the line
MovementLineDropShadowColor=0,0,0  ; RGB color, only with a shadow
```

[`AlwaysShowActionLines`](/keys/alwaysshowactionlines/) determines how long the line is visible.

On a [waypoint path](/systems/waypoint-paths/), the movement line only goes to the next destination on the path. The lines of the path itself don't use these settings.

### Queued moves

When the player holds `Q` and clicks several places, the selected vehicles and infantry go to these places one after the other. The movement line goes to the first destination. From there, more lines go on from each destination to the next:

```ini title="ui.ini"
[Ingame]
ShowNavComQueueLines=yes             ; boolean, no: only the movement line
NavComQueueLineColor=74,77,255       ; RGB color
NavComQueueLineDashed=no             ; boolean, yes: moving dashes
NavComQueueLineThick=no              ; boolean, yes: 2 pixels thick
NavComQueueLineDropShadow=no         ; boolean, yes: shadow below the lines
NavComQueueLineDropShadowColor=0,0,0 ; RGB color, only with a shadow
```

## Target lines

A line goes from a selected unit to its target, even before the target is in range:

```ini title="ui.ini"
[Ingame]
TargetLineColor=173,0,0            ; RGB color
TargetLineDashed=no                ; boolean, yes: moving dashes
TargetLineThick=no                 ; boolean, yes: 2 pixels thick instead of 1
TargetLineDropShadow=no            ; boolean, yes: shadow below the line
TargetLineDropShadowColor=0,0,0    ; RGB color, only with a shadow
```

If the target is a moving vehicle, the line ends ahead of it, because the unit aims at the place where the vehicle will be.

[`AlwaysShowActionLines`](/keys/alwaysshowactionlines/) determines how long the line is visible.

## Sighting laser

A vehicle can show a thin line to its target after each shot. It does no damage. For a weapon that fires a laser beam, use [`IsLaser`](/keys/islaser/) instead.

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
TargetLaser=no          ; boolean, yes: has a sighting laser
```

The other settings are for the sighting lasers of all vehicles:

```ini title="ui.ini"
[Ingame]
TargetLaserTime=15                 ; integer, frames, visible after each shot
TargetLaserColor=173,0,0           ; RGB color
TargetLaserDashed=yes              ; boolean, yes: flickering dots
TargetLaserThick=no                ; boolean, yes: 2 pixels thick instead of 1
TargetLaserDropShadow=no           ; boolean, yes: shadow below the line
TargetLaserDropShadowColor=0,0,0   ; RGB color, only with a shadow
```

Normally only the player who owns the vehicle sees its laser, and the vehicle doesn't have to be selected. The laser follows the target, or a place ahead of a moving vehicle, and disappears early if the vehicle that fired no longer has a target.

`UnitActionLines` and `AlwaysShowActionLines` have no effect on it.
