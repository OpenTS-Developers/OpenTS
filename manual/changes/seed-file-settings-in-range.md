---
title: Fix wrong or missing settings in map seed files causing hangs and different maps
category: fix
release: 0.2.0
targets:
- type: format
  id: map-seed
  effect: changed
- type: system
  id: map-generation
  effect: changed
credit:
- ZivDero
---

When a [map seed file](/formats/map-seed/) or a map file with `RandomMap=yes` is played, each value in `[RandomMap]` that is too low or too high is now changed to one that the random map dialog allows. Missing settings use their defaults.

In a seed file, a `RegionSize` below `-10` made the game hang, and the generator couldn't handle other wrong values, such as `NumPlayers=9`. A missing setting had the value from the last generated map, so two computers could build different maps.

`Seed=-1` in a seed file is now `0`, so the file gives the same map as with `Seed=0`.
