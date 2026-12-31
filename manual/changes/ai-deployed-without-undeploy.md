---
title: Fix the AI selling deployed artillery, tick tanks and Juggernauts that can't undeploy
category: fix
release: 0.2.0
targets:
- type: key
  id: TickTank
  effect: changed
- type: key
  id: Artillary
  effect: changed
- type: key
  id: IsJuggernaut
  effect: changed
credit: [ZivDero, Rampastring]
---

If the AI had a building with [`TickTank=yes`](/keys/ticktank/), [`Artillary=yes`](/keys/artillary/) or [`IsJuggernaut=yes`](/keys/isjuggernaut/) but without [`UndeploysInto`](/keys/undeploysinto/), it sold the building when it got a target that was out of range. Now the building stays deployed. With `UndeploysInto`, it can still undeploy.

Rampastring is credited for the Vinifera fix this follows.
