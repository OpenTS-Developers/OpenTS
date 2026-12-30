---
title: Add action lines for queued moves, with settings for their look in ui.ini
category: feature
release: 0.2.0
targets:
- type: format
  id: ui-ini
  effect: added
- type: system
  id: action-lines
  effect: added
- type: key
  id: UnitActionLines
  effect: changed
- type: key
  id: AlwaysShowActionLines
  effect: added
- type: key
  id: MovementLineDashed
  effect: added
- type: key
  id: MovementLineDropShadow
  effect: added
- type: key
  id: MovementLineThick
  effect: added
- type: key
  id: MovementLineColor
  effect: added
- type: key
  id: MovementLineDropShadowColor
  effect: added
- type: key
  id: TargetLineDashed
  effect: added
- type: key
  id: TargetLineDropShadow
  effect: added
- type: key
  id: TargetLineThick
  effect: added
- type: key
  id: TargetLineColor
  effect: added
- type: key
  id: TargetLineDropShadowColor
  effect: added
- type: key
  id: TargetLaserDashed
  effect: added
- type: key
  id: TargetLaserDropShadow
  effect: added
- type: key
  id: TargetLaserThick
  effect: added
- type: key
  id: TargetLaserColor
  effect: added
- type: key
  id: TargetLaserDropShadowColor
  effect: added
- type: key
  id: TargetLaserTime
  effect: added
- type: key
  id: ShowNavComQueueLines
  effect: added
- type: key
  id: NavComQueueLineDashed
  effect: added
- type: key
  id: NavComQueueLineDropShadow
  effect: added
- type: key
  id: NavComQueueLineThick
  effect: added
- type: key
  id: NavComQueueLineColor
  effect: added
- type: key
  id: NavComQueueLineDropShadowColor
  effect: added
credit: [ZivDero, CCHyper, tomsons26]
---

Selected units now show the line to their destination and the one to their target at the same time. Before, only one of them was visible. More lines show the [queued moves](/systems/action-lines/#queued-moves), and form a ring if the queue is a loop. All lines are also visible while the player holds the key for queued moves.

The new optional file [`ui.ini`](/formats/ui-ini/) has these settings in `[Ingame]`:

- [`AlwaysShowActionLines=yes`](/keys/alwaysshowactionlines/) shows the lines for as long as the unit is selected, if [`UnitActionLines`](/keys/unitactionlines/) in `sun.ini` is on.
- [`ShowNavComQueueLines=no`](/keys/shownavcomqueuelines/) hides the lines of queued moves.
- The color, dashes, thickness and shadow of each type of [line](/systems/action-lines/) can be changed.
- The settings that start with `TargetLaser` change the [sighting laser](/systems/action-lines/#sighting-laser) of vehicles with [`TargetLaser=yes`](/keys/targetlaser/), and [`TargetLaserTime`](/keys/targetlasertime/) sets how long it is visible after each shot.

Without `ui.ini`, the lines to destinations and targets look the same as before.

The settings have the same names as in the `ui.ini` of Vinifera, so you can use the ones for action lines from there. CCHyper and tomsons26 are credited for them.
