---
title: Allow maps to give units, triggers and teams to the player at a starting position
category: feature
release: 0.2.0
targets:
- type: format
  id: scenario-objects
  effect: changed
- type: system
  id: starting-forces
  effect: changed
- type: key
  id: House
  effect: changed
credit:
- ZivDero
- Iran
- Rampastring
---

In skirmish and multiplayer maps, `Spawn1` to `Spawn8` or `<Player @ A>` to `<Player @ H>` can now be the owner of units, buildings, [triggers](/formats/scenario-triggers/) and [TeamTypes](/keys/house/). They mean whoever starts at this [position](/formats/scenario-objects/#spawn-houses). In triggers and scripts that take the number of a house, the positions have the numbers `50` to `57`, or `4475` to `4482`.

If nobody starts at a position, its units, buildings and triggers are missing, and its TeamTypes create no teams.

Iran is credited for the CnCNet spawner houses that this follows, and Rampastring for later fixes to them.
