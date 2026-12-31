---
title: Fix harvesters stopping when their refinery is lost on the way
category: fix
release: 0.2.0
targets:
- type: system
  id: tiberium
  effect: changed
- type: system
  id: veins
  effect: changed
credit: [ZivDero, Rampastring]
---

If a refinery was destroyed, sold or captured before a player's harvester arrived, the harvester stopped and guarded, unless it happened to be on Tiberium (or veins, for a vein harvester). Now it goes back to harvesting, or drives to another refinery if it is full. Harvesters of the AI already went back to work.

Rampastring is credited for the ts-patches change this follows.
