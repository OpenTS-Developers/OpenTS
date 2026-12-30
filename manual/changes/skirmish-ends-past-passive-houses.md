---
title: Fix skirmishes that don't end when only allies are left
category: fix
release: 0.2.0
targets:
- type: key
  id: MultiplayPassive
  effect: changed
- type: system
  id: observers
  effect: changed
credit: [ZivDero, dkeeton]
---

A skirmish now [ends](/systems/leaving-a-match/#match-end) when all remaining players are allied, as in multiplayer. Before, a skirmish with an allied AI went on after the last enemy was defeated, because countries with [`MultiplayPassive=yes`](/keys/multiplaypassive/), such as `Neutral`, counted too.

dkeeton is credited for the ts-patches change that this follows.
