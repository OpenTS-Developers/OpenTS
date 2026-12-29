---
title: Destroyed ships can now sink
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

Every vehicle that was destroyed on water exploded like on land. Now a vehicle with [`Naval=yes`](/keys/naval/#scope-unittype), but without [`Underwater=yes`](/keys/underwater/), [sinks](/systems/destruction-and-debris/#sinking-ships) if its `Weight` is at least [`ShipSinkingWeight`](/keys/shipsinkingweight/), which is `3` by default. This takes about 80 frames, but the ship counts as destroyed from the beginning. [`Sinks`](/keys/sinks/) turns it on or off for a single vehicle. Vehicles on a bridge, or with [`DeathFrames`](/keys/deathframes/) in their artwork, never sink when they are destroyed.

A sinking vehicle plays its [`VoiceSinking`](/keys/voicesinking/) and [`SinkingSound`](/keys/sinkingsound/) once, even if it sinks because ice breaks. If it has no `SinkingSound`, the one in `[AudioVisual]` is used.

No original vehicle has `Naval=yes`, so all of them still explode.
