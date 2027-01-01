---
title: Units and buildings can now see farther than 10 cells
category: feature
release: 0.3.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: key
  id: Sight
  effect: changed
- type: key
  id: AttackingAircraftSightRange
  effect: changed
- type: key
  id: AircraftFogReveal
  effect: changed
- type: key
  id: RevealTriggerRadius
  effect: changed
- type: key
  id: DropZoneRadius
  effect: changed
credit:
- JoyfulShush
---

[`Sight`](/keys/sight/) had a limit of 10 cells, even with a bonus from [height](/systems/map-visibility/#height) or [rank](/systems/veterancy/#sight). This limit is gone. The same applies to [`AttackingAircraftSightRange`](/keys/attackingaircraftsightrange/), [`AircraftFogReveal`](/keys/aircraftfogreveal/), [`DropZoneRadius`](/keys/dropzoneradius/) and the trigger action [Reveal around waypoint](/mapping/actions/taction-reveal-some/) with [`RevealTriggerRadius`](/keys/revealtriggerradius/).

If your mod or map already has higher values, they now take effect.
