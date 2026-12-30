---
title: Units that are stopped now guard instead of continuing with their old order
category: feature
release: 0.2.0
targets:
- type: command
  id: StopObject
  effect: changed
credit: [ZivDero, dkeeton]
---

With the [Stop](/commands/stopobject/) hotkey, all units except aircraft now switch to the `Guard` mission where they are. Before, only harvesters did this, and only while they were harvesting. All others lost their destination and target, but not their order: a unit on `Area Guard` went back to the place that it guarded, a unit on `Hunt` looked for a new target, and a transport continued to unload. Aircraft still keep their order.

dkeeton is credited for the ts-patches change that this follows.
