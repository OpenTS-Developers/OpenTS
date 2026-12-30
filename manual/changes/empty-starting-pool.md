---
title: Fix crashes at the start of a match when there are no starting units to choose from
category: fix
release: 0.2.0
targets:
- type: key
  id: AllowedToStartInMultiplayer
  effect: changed
credit: [ZivDero, CCHyper, JoyfulShush]
---

The game no longer crashes if [`AllowedToStartInMultiplayer=no`](/keys/allowedtostartinmultiplayer/) is set on all infantry and on all vehicles except the MCV. Everyone then starts with only the MCV, or without any units if Bases is turned off.

It also crashed when there was no suitable unit left for one of the players:

- if all allowed units were above the tech level or didn't have the player's country in `Owner`
- if two thirds of the value of the [starting units](/systems/starting-forces/#starting-units) was used up, and there was no infantry for the rest

These players now start with the units that they already have.

In Vinifera, CCHyper wrote the check of the average price that this is based on, and JoyfulShush the one for choosing the units.
