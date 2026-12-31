---
title: Allow mods to move the control group numbers of units and buildings
category: feature
release: 0.2.0
targets:
- type: key
  id: UnitGroupNumberOffset
  effect: added
- type: key
  id: InfantryGroupNumberOffset
  effect: added
- type: key
  id: BuildingGroupNumberOffset
  effect: added
- type: key
  id: AircraftGroupNumberOffset
  effect: added
- type: key
  id: UnitWithPipGroupNumberOffset
  effect: added
- type: key
  id: InfantryWithPipGroupNumberOffset
  effect: added
- type: key
  id: BuildingWithPipGroupNumberOffset
  effect: added
- type: key
  id: AircraftWithPipGroupNumberOffset
  effect: added
- type: format
  id: ui-ini
  effect: changed
credit: [ZivDero]
---

Eight settings in the new `[Pips]` section of [`ui.ini`](/formats/ui-ini/#control-group-numbers) set the position of the [control group number](/systems/band-selection/#group-numbers) on vehicles, infantry, aircraft and buildings, with and without pips. By default, the numbers are where they were before.

The settings have the same names as in Vinifera, but Vinifera reads them from `[Ingame]`.
