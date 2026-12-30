---
title: Fix players being able to order vehicle thieves to steal from allies
category: fix
release: 0.2.0
targets:
- type: key
  id: VehicleThief
  effect: changed
credit: [ZivDero, Rampastring]
---

A player's infantry with [`VehicleThief=yes`](/keys/vehiclethief/) had the enter cursor over the vehicles of allies, and a click ordered it to steal them. The cursor now only appears over vehicles of players who aren't allies.

Rampastring is credited for the Vinifera fix that this follows.
