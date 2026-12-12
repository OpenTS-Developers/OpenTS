---
title: Let a sight range above ten cells take effect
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

Sight used to stop at ten cells. A longer sight range or a bonus from height or veterancy can now reveal ground beyond ten cells. The same limit has been removed for aircraft fire, fog lifted by aircraft, drop zone flares and the **Reveal around waypoint** action.
