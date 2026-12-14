---
title: Let destroyed ships sink
category: feature
release: 0.3.0
targets:
- type: key
  id: Sinks
  effect: added
- type: key
  id: ShipSinkingWeight
  effect: added
- type: key
  id: SinkingSound
  effect: added
- type: key
  id: SinkingSound
  scope: unittype
  effect: added
- type: key
  id: SinkingSound
  scope: global-rules
  effect: added
- type: key
  id: VoiceSinking
  effect: added
- type: system
  id: destruction-and-debris
  effect: changed
credit: [ZivDero]
---

A vehicle destroyed on water exploded like one destroyed on land. A `Naval=yes` vehicle whose `Weight` is at least the new `ShipSinkingWeight=` under `[General]`, which defaults to `3`, now sinks instead, unless its artwork declares `DeathFrames` or it is on a bridge. `Sinks=` on a vehicle type overrides the weight rule. The kill is credited and the loss announced when the vehicle is destroyed, and it goes under in a little over five seconds, laying wakes as it sinks.

A sinking vehicle plays its `VoiceSinking=` and `SinkingSound=` once, or the `SinkingSound=` under `[AudioVisual]` when its type sets none. The sounds also play for a vehicle that sinks through ice. No stock vehicle type sets `Naval=yes`, so stock vehicles still explode.
