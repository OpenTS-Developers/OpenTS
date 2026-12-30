---
title: Add the speed type FloatBeach for ships that can go onto beaches
category: feature
release: 0.3.0
targets:
- type: enum
  id: SpeedType
  effect: changed
- type: system
  id: movement-and-terrain
  effect: changed
credit:
- ZivDero
---

A vehicle with [`SpeedType=FloatBeach`](/keys/speedtype/) can only enter land types that have a `FloatBeach` percentage above `0%` in their section of `rules.ini`, such as `[Water]` or `[Beach]`. The original `rules.ini` doesn't have these lines, so add them in your mod.
