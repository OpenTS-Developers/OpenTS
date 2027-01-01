---
title: Fix random start positions close to other players
category: fix
release: 0.3.0
targets:
- type: system
  id: starting-forces
  effect: changed
credit:
- ZivDero
- Rampastring
---

If a map has too few [start positions](/systems/starting-forces/#starting-positions), the game now compares 20 random places for each remaining player and takes the one farthest from everyone else. It leaves out places with Tiberium or other overlays, and nobody starts under a bridge. If there is no such place, or the random units don't fit, the match starts anyway. Before, it never finished loading. Rampastring is credited for the Vinifera fix that this follows.
