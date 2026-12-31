---
title: Radar
summary: "When a player has the radar map, what it shows in which color, and how to change the rectangles that point out attacks."
category: maps-scenarios
keys:
  - FlashFrameTime
  - FreeRadar
  - FreeRadarOnLowPower
  - Radar
  - RadarCombatFlashTime
  - RadarEventColorSpeed
  - RadarEventDurations
  - RadarEventMinRadius
  - RadarEventRotationSpeed
  - RadarEventSpeed
  - RadarEventSuppressionDistances
  - RadarEventVisibilityDurations
  - RadarOff
  - RadarOn
  - RadarVisible
related:
  - type: enum
    id: RadarEventType
  - type: action
    id: TACTION_RADAR_EVENT
  - type: command
    id: CenterOnRadarEvent
  - type: system
    id: map-visibility
  - type: system
    id: power
  - type: system
    id: cloaking
  - type: system
    id: capture
  - type: system
    id: observers
---

## Radar map

The player has the radar map while they own a radar building and have enough power. A mission or map can also give it to all players without a building:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Radar=no                ; boolean, yes: gives its owner the radar

[AudioVisual]
RadarOn=                ; VocType, when the radar turns on
RadarOff=               ; VocType, when the radar turns off
```

```ini title="map file"
[Basic]
FreeRadar=no            ; boolean, yes: no radar building needed
FreeRadarOnLowPower=no  ; boolean, yes: with low power too, needs FreeRadar
```

A radar building doesn't work while it is switched off, disabled by an [EMP](/systems/emp-pulse/#disabled-units-and-buildings) or being sold. In a mission, a radar building that the player hasn't discovered yet doesn't work either.

[Low power](/systems/power/#low-power) and [ion storms](/systems/ion-storms/) turn the radar off, even with `FreeRadar=yes`. If `FreeRadarOnLowPower=yes` is set too, only ion storms do. [Observers](/systems/observers/) always have the radar.

### Colors

The radar shows the playable area ([`LocalSize`](/keys/localsize/)), scaled to fit into 140×108 pixels. On large maps, several cells share a pixel.

| On the map | Color on the radar |
| --- | --- |
| Units and buildings | The color of their owner, except for [disguised](/systems/capture/#disguise) infantry. A unit is a single pixel |
| Trees and other terrain objects, walls, Tiberium, veins, crates | The [radar color](/formats/shp/#radar-color) in their SHP, even for walls that belong to a player |
| Ground | The color in its tile file, with the [radar brightness](/systems/theaters/#radar-brightness) of the theater |
| Shroud | Black |

[Fog](/systems/map-visibility/) doesn't hide the ground: the radar shows walls and Tiberium there as they are now, even when the player hasn't seen the change.

### Visibility

The player's own units and buildings are normally on the radar, even while they are cloaked or underground. Those of other players, including allies, are only on it while the player has [sensor coverage](/systems/cloaking/#sensor-coverage) there, or while all of this is true:

- They aren't under the shroud or fog.
- They aren't cloaked or underground.

To always show a unit or building to everyone:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
RadarVisible=no         ; boolean, yes: always on the radar of all players
```

There is no setting that hides a type only on the radar. [`Invisible=yes`](/keys/invisible/) does it, but also hides the unit or building from other players on the map. Units can get the [ability](/systems/veterancy/#abilities) `RADAR_INVISIBLE` with a promotion, which hides them from the radar of other players without sensor coverage.

### Damage flash

When one of the player's own units or buildings is damaged, it flashes on the radar in the inverted color:

```ini title="rules.ini"
[General]
RadarCombatFlashTime=21 ; integer, frames, 0 is off, 3 * FlashFrameTime or more
FlashFrameTime=7        ; integer, frames until the color changes, above 0
```

The color changes every `FlashFrameTime` frames. If `RadarCombatFlashTime` is 3 times as long, the color is normal, inverted and normal again. That is one flash. For two flashes, make it 5 times as long.

### Clicks

A left click on the radar moves the view to this place. If units are selected, the click normally gives them an order for this place instead, like a click on the map.

## Radar events

A radar event shows the player where something happens: a rectangle closes in on the place on the radar map and stays there for a while. These settings are lists with one value for each type of event:

```ini title="rules.ini"
[General]
RadarEventDurations=            ; list of 6 integers, frames
RadarEventVisibilityDurations=  ; list of 6 integers, frames, not above Durations
RadarEventSuppressionDistances= ; list of 6 integers, cells
```

Always set all six values, in this order:

| Event | Cause | Colors |
| --- | --- | --- |
| Combat | Only a trigger | Orange and dark red |
| Non-combat | Only a trigger | Light and dark green |
| Drop zone | Only a trigger | Light and dark green |
| Base attacked | A building of the player is attacked. Deployed vehicles don't count, except construction yards. Only once per [`SpeakDelay`](/keys/speakdelay/) | Orange and dark red |
| Harvester attacked | A vehicle of the player with [`Harvester=yes`](/keys/harvester/#scope-unittype) is damaged by somebody, but not destroyed | Orange and dark red |
| Enemy sensed | A cloaked or underground enemy is in the player's [sensor coverage](/systems/cloaking/#sensor-coverage), but not under the shroud or fog | Yellow and dark yellow |

The rectangle is visible for the time in `RadarEventVisibilityDurations`. The event itself lasts for the time in `RadarEventDurations`, which should be at least as long. Both times start when the rectangle has closed in and stopped turning.

Until the event ends, there is no second one of the same type within the distance in `RadarEventSuppressionDistances`. This only works for combat, harvester attacked and enemy sensed.

EVA normally announces the last three types, even while the player has no radar. If an event is suppressed, its announcement is too.

### Triggers

The trigger action [Create Radar Event](/mapping/actions/taction-radar-event/) can create all six types at a waypoint. The event is for all players, and EVA says nothing. With the hotkey [Goto Radar Event](/commands/centeronradarevent/), they can jump to it.

### Rectangle

The rectangle starts around the whole radar map and turns while it closes in. At the place of the event, it stops turning and pulses between its two colors:

```ini title="rules.ini"
[General]
RadarEventSpeed=1           ; float, radar pixels per redraw, above 0
RadarEventRotationSpeed=.1  ; float, radians per redraw, above 0
RadarEventMinRadius=5       ; integer, radar pixels, final size, 2 or more
RadarEventColorSpeed=.05    ; float, part of the color change per redraw
```

The game often redraws the screen several times per game frame, so how fast the rectangle moves depends on the game speed and the computer. The colors can't be changed.
