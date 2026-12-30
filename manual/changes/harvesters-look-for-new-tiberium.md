---
title: Fix harvesters staying idle after they once found no Tiberium
category: fix
release: 0.3.0
targets:
- type: system
  id: harvesting
  effect: changed
- type: system
  id: veins
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

Harvesters that found no Tiberium stopped looking for it, and the AI no longer replaced lost harvesters. Now they look again every few seconds, and harvest as soon as Tiberium grows within their range. They need a refinery for this. Weeders do the same with veins. An AI that has lost all its harvesters builds a new one even if they had found no Tiberium.

A harvester that a player stops or sends somewhere else still waits there.

The game also no longer crashes when a harvester finds no Tiberium and [`RepairBay`](/keys/repairbay/) isn't set.

JoyfulShush is credited for the Vinifera fix that this follows.
