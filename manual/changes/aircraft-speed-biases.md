---
title: Aircraft get the speed bonuses of difficulty levels, countries and veterans
category: fix
release: 0.2.0
targets:
- type: key
  id: Airspeed
  scope: difficulty-settings
  effect: changed
- type: key
  id: Airspeed
  scope: housetype
  effect: changed
- type: key
  id: VeteranSpeed
  effect: changed
- type: system
  id: movement-and-terrain
  effect: changed
- type: system
  id: difficulty
  effect: changed
- type: system
  id: veterancy
  effect: changed
credit:
- JoyfulShush
---

Aircraft with the `Fly` locomotor always flew at their [`Speed`](/keys/speed/#scope-aircrafttype). Now these settings in `rules.ini` change it too:

- [`Airspeed`](/keys/airspeed/) of the [difficulty level](/systems/difficulty/#multipliers), and of the [country](/systems/countries/#bonuses) outside of campaigns
- [`GameSpeedBias`](/keys/gamespeedbias/) in `[General]`
- [`VeteranSpeed`](/keys/veteranspeed/) in `[General]`, for aircraft with the [ability](/systems/veterancy/#abilities) `FASTER` at the rank that has it. By default, it doubles their speed

If your mod already uses one of them, check whether its aircraft are now too fast or too slow.
