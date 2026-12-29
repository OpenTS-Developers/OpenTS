---
title: Allow each side to have its own survivors and disguise
category: feature
release: 0.3.0
targets:
- type: key
  id: Crew
  scope: side
  effect: added
- type: key
  id: Technician
  scope: side
  effect: added
- type: key
  id: Engineer
  scope: side
  effect: added
- type: key
  id: Disguise
  scope: side
  effect: added
- type: key
  id: SurvivorDivisor
  scope: side
  effect: added
- type: system
  id: capture
  effect: changed
credit:
- JoyfulShush
- ZivDero
---

A side can now set [`Crew`](/keys/crew/#scope-side), [`Engineer`](/keys/engineer/#scope-side), [`Technician`](/keys/technician/#scope-side), [`Disguise`](/keys/disguise/#scope-side) and [`SurvivorDivisor`](/keys/survivordivisor/#scope-side) in its own section of `rules.ini`, such as `[GDI]`. They replace the settings in `[General]` for the units and buildings of [this side](/systems/destruction-and-debris/#survivor-types). For a house with [`ActsLike`](/keys/actslike/), the side of the country in `ActsLike` counts. If a side doesn't set one of them, the one in `[General]` is still used.

ZivDero wrote the original version for Vinifera.
