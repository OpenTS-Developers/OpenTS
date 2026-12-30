---
title: Shroud and fog
summary: "How far units and buildings see, what they share with allies, and how to use the fog of war or let the shroud grow back."
category: maps-scenarios
keys:
  - AircraftFogReveal
  - AllyReveal
  - AttackingAircraftSightRange
  - DropZoneRadius
  - EliteSight
  - FogOfWar
  - FogRate
  - LeptonsPerSightIncrease
  - RevealByHeight
  - ShroudGrow
  - ShroudRate
  - Sight
  - VeteranSight
related:
  - type: system
    id: cloaking
  - type: system
    id: veterancy
  - type: system
    id: crates
  - type: system
    id: observers
  - type: system
    id: movement-and-terrain
  - type: action
    id: TACTION_REVEAL_ALL
  - type: action
    id: TACTION_REVEAL_SOME
  - type: action
    id: TACTION_REVEAL_ZONE
  - type: action
    id: TACTION_CREEP_SHADOW
  - type: action
    id: TACTION_RESHROUD
  - type: mission
    id: TMISSION_REVEAL
  - type: mission
    id: TMISSION_RESHROUD
---

- The **shroud** is black and covers everything that a player hasn't explored yet. At the start of a map, it covers everything except what the player's units and buildings see.
- The **fog of war** is optional. It darkens the places that a player has explored but doesn't see at the moment, and hides the units there.

Each player has their own shroud and fog.

## Sight

Units and buildings reveal the map around them. This removes both the shroud and the fog:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Sight=0                 ; integer, cells
```

[Veterans and elites](/systems/veterancy/#sight) can have a different sight range.

Some units normally don't reveal the map while they move:

- subterranean units, until they surface
- vehicles with the jumpjet locomotor, until they land
- vehicles with the levitate locomotor

### Height

Units and buildings see farther when they are higher up, but they normally can't see ground that is much higher than they are:

```ini title="rules.ini"
[General]
LeptonsPerSightIncrease=50 ; integer, leptons, above 0, height for 10% more
RevealByHeight=yes      ; boolean, no: they see much higher ground too
```

Height is measured from level `0` of the map. Units on a hill get the bonus of `LeptonsPerSightIncrease`, and so do jumpjets in the air. Aircraft don't get it.

With `RevealByHeight=yes`, ground that is about 4 or more levels higher than the unit stays under the shroud. This is why players don't see the top of a high cliff until one of their units gets up there or flies over it. A hill normally doesn't hide what is behind it.

### Allies

Players normally see what the units and buildings of their allies see:

```ini title="rules.ini"
[AudioVisual]
AllyReveal=yes          ; boolean
```

They don't get to see the ground that an ally explored earlier.

This also works if only one of the two has allied with the other. If player A allies with player B, B immediately sees what A's units and buildings see. A only sees what B's units and buildings see when B allies with A too.

In missions, the buildings of an allied AI are visible from the start. Its vehicles and infantry normally don't reveal anything until they move, so they can be under the shroud when the mission begins.

### Aircraft

When a player's aircraft fires near or into the shroud, it can reveal more of the map than its `Sight` does:

```ini title="rules.ini"
[General]
AttackingAircraftSightRange=5 ; integer, cells, more than the aircraft's Sight
```

This happens with every shot. Aircraft of the AI don't do it.

### Other reveals

| What reveals the map | What the player sees | Removes the fog too |
| --- | --- | --- |
| A unit or building that fires at one of the player's units or buildings from the shroud or fog | 2 cells around the attacker | Yes |
| A [spy](/systems/capture/#spies) of the player in a building with `Radar=yes` | What all units and buildings of the building's owner see | Yes |
| A [limpet](/systems/deploying/#limpet-drones) of the player | What the unit with the limpet sees | Yes |
| The [crate](/systems/crates/) `Reveal` | The whole map | No |
| The trigger action [Reveal all map](/mapping/actions/taction-reveal-all/) | The whole map | Yes |
| The team mission [Reveal map](/mapping/missions/tmission-reveal/) | The whole map | No |
| The trigger action [Reveal around waypoint...](/mapping/actions/taction-reveal-some/) | A circle around a waypoint | Yes |
| The trigger action [Reveal zone of waypoint...](/mapping/actions/taction-reveal-zone/) | Roughly the area that vehicles can drive to from a waypoint | Yes |
| A drop zone flare | [`DropZoneRadius`](/keys/dropzoneradius/) cells around the flare | Yes |
| A [talk bubble](/keys/talkbubbletime/) | 2 cells around the unit that talks | Yes |

Triggers, team missions, flares and talk bubbles reveal the map for all human players.

To start a mission with a revealed map, use "Reveal all map" in a trigger that fires at the beginning.

Once the whole map has been revealed for a player, revealing it again does nothing until it is [reshrouded](/systems/map-visibility/#reshrouding), even if some shroud or fog has come back. The trigger actions that reveal only a part of the map don't work then either.

## Shroud

What a player has explored normally stays revealed. You can let the shroud grow back where nobody is watching:

```ini title="rules.ini"
[AudioVisual]
ShroudGrow=no           ; boolean
ShroudRate=4            ; float, minutes at 15 fps, needs ShroudGrow=yes
```

Each time, the shroud grows by 1 cell from its edges, so it never appears in the middle of a revealed area. Ground that the player's buildings and the units on the ground see stays revealed.

The same goes for what [allies](/systems/map-visibility/#allies) see, with one exception: in missions, the shroud also grows over vehicles and infantry of an allied AI while they stand still. They reveal the map again when they move.

### Reshrouding

These cover the map again, even with `ShroudGrow=no`:

- The trigger action [Reshroud map](/mapping/actions/taction-reshroud/) and the [team mission](/mapping/missions/tmission-reshroud/) with the same name cover the whole map for all human players.
- The [crate](/systems/crates/) `Darkness` covers the whole map for the player who picks it up.
- The trigger action [Grow shroud one 'step'](/mapping/actions/taction-creep-shadow/) lets the shroud grow by 1 cell, once.

"Reshroud map" and `Darkness` also bring back the fog, if it is turned on. What the player's units on the ground and buildings see is revealed again immediately.

## Fog of war

The fog of war covers what a player has explored but doesn't see at the moment. For a mission, you can turn it on in the map:

```ini title="map file"
[SpecialFlags]
FogOfWar=no             ; boolean, yes: fog in this mission
```

In skirmish and multiplayer, the players choose it with the game option "Fog Of War", and the setting in the map is ignored. A client sets `FogOfWar` in [`spawn.ini`](/formats/spawn-ini/).

These settings apply to all types of games:

```ini title="rules.ini"
[AudioVisual]
FogRate=.05             ; float, minutes at 15 fps, 0: it never comes back

[General]
AircraftFogReveal=6     ; integer, cells, for aircraft with Sight=0
```

When units leave a place, the fog comes back in the same way as the [shroud](/systems/map-visibility/#shroud): by 1 cell from its edges every `FogRate` minutes. It doesn't need `ShroudGrow=yes`.

Aircraft with `Sight=0` remove the fog while they fly, but not the shroud.

### Under the fog

- **Units** are hidden. So are deployed vehicles, except construction yards.
- **Buildings** that are completely under the fog look as they did when the player last saw them, even if they have been damaged, sold or destroyed since. New buildings aren't visible until the player sees the place again.
- **Tiberium, walls and trees** are shown as they are now, except animated trees such as Tiberium trees, which disappear.

[Animations](/systems/animations/#fog-of-war) are normally hidden too. The [radar map](/systems/radar/) still shows the terrain, but normally no units or buildings.

Players can send units into the fog. A click on an enemy building there is normally only a move order, not an attack. To attack the place, they can hold Ctrl.

## AI

The shroud and the fog don't affect how the AI chooses its targets. It also attacks units and buildings that it has never seen.

## Artwork

The shroud uses `SHROUD.SHP`, and the fog uses `FOG.SHP`. While the fog of war is on, the shroud uses `FOG.SHP` too. If you change one of the files, change the other in the same way, with the same 47 frames in the same order.
