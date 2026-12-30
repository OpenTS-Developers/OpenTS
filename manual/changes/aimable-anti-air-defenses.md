---
title: Allow players to order air defenses to attack an aircraft
category: balance
release: 0.2.0
targets:
- type: key
  id: SAM
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
breaking: false
credit:
- ZivDero
- dkeeton
---

Defenses whose weapon can only hit targets in the air, such as the original SAM sites, used to ignore attack orders and only chose targets automatically. Now players can order them to attack an aircraft in the air that is in range. The attack cursor only appears over targets that the weapon can hit, so not over the ground, units on the ground or aircraft that have landed.

A client doesn't have to set `AimableSams` in [`spawn.ini`](/formats/spawn-ini/) for this. The game ignores it.

dkeeton is credited for the ts-patches patch this follows, which enabled the order through `AimableSams`.
