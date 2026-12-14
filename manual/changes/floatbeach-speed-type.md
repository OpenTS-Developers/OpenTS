---
title: Add the FloatBeach speed type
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

[`SpeedType=FloatBeach`](/keys/speedtype/) is a new speed type for watercraft that also land on beaches. A vehicle with it can enter only the land types whose `rules.ini` section, such as `[Water]` or `[Beach]`, has a `FloatBeach=` percentage above zero. The game's `rules.ini` has no `FloatBeach=` lines, so a mod must add them.
