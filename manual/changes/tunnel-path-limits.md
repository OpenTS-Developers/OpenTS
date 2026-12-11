---
title: Read tunnel paths of any length and skip broken ones
category: fix
release: 0.3.0
targets:
- type: system
  id: movement-and-terrain
  effect: changed
credit:
- ZivDero
---

A `[Tubes]` entry now takes any number of steps before its closing `-1`. An entry with 100 or more steps used to keep only the first 100 and lose its end, so an object passing through that tunnel could move past its last step to wrong cells or crash the game.

An entry with no steps, or with a step that is not a facing from `0` to `7`, is now skipped, and objects cannot enter its tunnel mouth. An entry with no steps used to crash the game when the first object entered it. Tunnel mouths with no `[Tubes]` entry, which random maps produce, cannot be entered either.
