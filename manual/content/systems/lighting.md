---
title: Lighting
summary: "How to set the brightness and color of a map, and how to add lamps, spotlights and other lights."
category: maps-scenarios
keys:
  - AlphaImage
  - Ambient
  - AmbientChangeRate
  - AmbientChangeStep
  - Blue
  - ExtraAircraftLight
  - ExtraInfantryLight
  - ExtraUnitLight
  - Green
  - Ground
  - HasSpotlight
  - Level
  - LightBlueTint
  - LightGreenTint
  - LightIntensity
  - LightRedTint
  - LightVisibility
  - Red
  - SpotlightAcceleration
  - SpotlightAngle
  - SpotlightLocationRadius
  - SpotlightMovementRadius
  - SpotlightRadius
  - SpotlightSpeed
related:
  - type: enum
    id: LightBehaviorType
  - type: action
    id: TACTION_SET_AMBIENT_LIGHT
  - type: action
    id: TACTION_CHANGE_SPOTLIGHT_BEHAVIOR
  - type: event
    id: TEVENT_ENEMY_IN_SPOTLIGHT_REPEATING
  - type: system
    id: ion-storms
  - type: system
    id: building-animations
  - type: system
    id: power
---

## Map lighting

Each map has its own brightness and color:

```ini title="map file"
[Lighting]
Ambient=1               ; float, brightness, 1 is normal
Red=1                   ; float, 1 is normal
Green=1                 ; float, 1 is normal
Blue=1                  ; float, 1 is normal
Ground=0                ; float, makes the whole map darker by this
Level=0                 ; float, brighter by this per height level, such as .01
```

Outside of ion storms, the three colors only change the [terrain](/systems/lighting/#brightness-and-color). To color it without making it brighter, leave the strongest color at `1` and lower the others. This is a dark map with blue light:

```ini title="map file"
[Lighting]
Ambient=.6
Red=.7
Green=.7
Blue=1
```

To make the whole map darker or brighter, use `Ambient`. The three colors don't change the brightness of units and most buildings.

The brightness is calculated for each cell:

```text
brightness = Ambient + building lights + Level × height level - Ground
terrain    = brightness × highest of Red, Green and Blue
             both at least 0 (black) and at most 2 (twice as bright as normal)
```

Ion storms can have [different lighting](/systems/ion-storms/#lighting).

### Brightness and color

Not everything on the map gets the brightness and color of its cell:

| | Brightness | Color |
| --- | --- | --- |
| Ground, bridges, trees, rocks, smudges, buildings with [`TerrainPalette=yes`](/keys/terrainpalette/) | Yes | Yes |
| Units, other buildings, walls, [Tiberium trees](/systems/tiberium/#tiberium-trees), most animations | Yes | No |
| Tiberium | No | No |

This applies to the lighting of the map and to [building lights](/systems/lighting/#building-lights).

The whole building has the brightness of its northernmost cell, or of the cell at its center with `TerrainPalette=yes`. You can make a building without `TerrainPalette=yes` brighter or darker with [`ExtraLight`](/keys/extralight/). Vehicles and infantry under a bridge are darker by `.5`.

### Changes during a mission

The trigger action [Set ambient light...](/mapping/actions/taction-set-ambient-light/) changes the brightness of the map. The map gets darker or brighter in steps:

```ini title="rules.ini"
[AudioVisual]
AmbientChangeRate=.2    ; float, minutes at 15 fps, time between two steps
AmbientChangeStep=.1    ; float, change per step, at least .01
```

The action needs the new brightness in hundredths: `50` is the same as `Ambient=.5`. During an ion storm, the change starts when the storm is over. The storm itself uses the same two settings.

To make the changes faster or slower for the rest of the mission, use [Set ambient step...](/mapping/actions/taction-set-ambient-step/) and [Set ambient rate...](/mapping/actions/taction-set-ambient-rate/). There are no actions for `Red`, `Green`, `Blue`, `Ground` and `Level`.

The events [Ambient light <= ...](/mapping/events/tevent-ambient-less-than/) and [Ambient light >= ...](/mapping/events/tevent-ambient-greater-than/) check the current brightness, even in the middle of a change. They ignore `Ground`, `Level` and building lights.

## Building lights

A building such as a lamp can light up the cells around it:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
LightIntensity=0        ; float, brightness at the building, 0 is no light
LightVisibility=5000    ; integer, leptons, radius, above 0
LightRedTint=1000       ; float, always set it, 0 adds no red
LightGreenTint=1000     ; float, always set it, 0 adds no green
LightBlueTint=1000      ; float, always set it, 0 adds no blue
```

`LightIntensity` is added to `Ambient` of the [map](/systems/lighting/#map-lighting), and the tints to `Red`, `Green` and `Blue`. The light is strongest at the building and fades out toward `LightVisibility`. Several lights add up.

The tints only color the terrain, not units and most buildings. They also need a `LightIntensity`, but a very low one is enough:

```ini title="rules.ini"
[REDLAMP]               ; red light post
LightIntensity=.01
LightVisibility=4000
LightRedTint=1.5
LightGreenTint=.01
LightBlueTint=.01
```

The light goes out while the building is switched off or disabled by an [EMP](/systems/emp-pulse/), but not during [low power](/systems/power/#buildings-that-need-power). For a light without a visible lamp, add [`InvisibleInGame=yes`](/keys/invisibleingame/).

Walls and building upgrades can't have a light, a [spotlight](/systems/lighting/#spotlights) or an [alpha image](/systems/lighting/#alpha-images). Set it on the building that the upgrade is for.

## Spotlights

A building can have a spotlight with a moving beam:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
HasSpotlight=no         ; boolean
```

The beam only lights up the picture. It doesn't clear the shroud or reveal cloaked units, but it can [set off triggers](/systems/lighting/#spotlight-triggers).

The beam normally sweeps back and forth. On a map, you can choose another [behavior](/reference/enums/spotlight-behavior/) for each building: circle around the building, follow a unit or stay off. The trigger action [Change Light Behavior](/mapping/actions/taction-change-spotlight-behavior/) changes it during the mission.

The beam goes out while the building is switched off or disabled by an [EMP](/systems/emp-pulse/). If the building [needs power](/systems/power/#buildings-that-need-power), it also goes out during low power. It then doesn't set off triggers either.

### Beam movement

These settings apply to all spotlights:

```ini title="rules.ini"
[General]
SpotlightLocationRadius=1000 ; integer, leptons, from building to light
SpotlightMovementRadius=2000 ; integer, leptons, higher by at least 10
SpotlightAngle=20            ; float, radians, 20 is far too much, try .5
SpotlightSpeed=.05           ; float, radians per frame
SpotlightAcceleration=.005   ; float, radians per frame, per frame, above 0
```

The light starts at `SpotlightLocationRadius` in front of the building and swings to both sides. "In front" is the direction that the building faces on the map, or north if a player builds it.

The light moves along an arc. The center of this arc is behind the building, at a distance of `SpotlightMovementRadius`, so higher values make the arc wider and flatter. When the beam is more than half of `SpotlightAngle` away from the middle, it slows down and then turns back.

### Spotlight triggers

A sweeping spotlight can set off a trigger when it finds a vehicle or infantry that isn't allied to the building's owner. This includes neutral and cloaked units, but not units on bridges or on much higher or lower ground:

```ini title="rules.ini"
[General]
SpotlightRadius=175     ; integer, leptons, how close to the light

[SOMEBUILDING]          ; BuildingType
HasSpotlight=no         ; boolean, yes: has a spotlight
```

Give the building a [persistent](/systems/trigger-springing/#persistence) tag with the event [Enemy In Spotlight... (repeating)](/mapping/events/tevent-enemy-in-spotlight-repeating/). With this trigger, the beam follows an intruder. The map needs [`NewINIFormat=4`](/keys/newiniformat/):

```ini title="map file"
[Triggers]
01000000=GDI,<none>,Follow intruder,0,1,1,1,0

[Events]
01000000=1,54,0,0       ; Enemy In Spotlight... (repeating)

[Actions]
01000000=1,52,0,3,0,0,0,0,A ; Change Light Behavior, 3 is follow

[Tags]
01000001=2,Follow intruder,01000000 ; 2 is persistent

[Structures]
0=GDI,GASPOT,256,50,60,0,01000001,0,0,1,0,1,None,None,None,0,0
```

When the intruder is destroyed or too far away from the building, the beam sweeps again and can find the next one. Each building needs its own tag and trigger, because the action changes all buildings with the trigger.

## Alpha images

An alpha image is an SHP file that brightens or darkens everything in its place on the screen, including units and Tiberium. It can have any shape, but no color:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType, also units and terrain objects
AlphaImage=             ; filename, without extension, up to 24 characters
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType, only if it plays until the mission ends
AlphaImage=             ; filename, without extension, up to 24 characters
```

The colors in the palette don't matter, only their numbers:

| Color in the SHP | Result |
| --- | --- |
| `0` | Black, not transparent |
| `127` | No change |
| `254` | Twice as bright |

Fill everything around the light with `127`, or it gets a black border.

Only the first frame is used. Save it without [compression](/formats/shp/#frame-records), or the light looks wrong and the game can crash. The file has to be in a [cached archive](/formats/mix/#caching), such as an `ECACHE` archive.

An alpha image doesn't move: it stays where the building or unit was placed on the map, or where the animation started. It is best for buildings and terrain objects.

Don't use one for an animation that can end or be removed: its light stays on the map, and a game that is saved afterward may fail to load.

## Unit brightness

Units can be brighter than the ground:

```ini title="rules.ini"
[AudioVisual]
ExtraUnitLight=0        ; float, all vehicles
ExtraInfantryLight=0    ; float, all infantry
ExtraAircraftLight=0    ; float, all aircraft
```

The value is added to the [brightness of the ground](/systems/lighting/#map-lighting). Even with this, nothing gets brighter than about twice as bright as normal.

Buildings have [`ExtraLight`](/keys/extralight/) instead, where `100` adds 10% of the normal brightness.
