---
title: Fix vehicles exploding when they are stopped on a service depot
category: fix
release: 0.2.0
targets:
- type: system
  id: repair
  effect: changed
- type: key
  id: C4Warhead
  effect: changed
credit: [ZivDero, dkeeton]
---

A vehicle that was stopped or got another order while it was driving onto a service depot was destroyed as soon as it arrived there. Now it moves off the building. The same applies to any other building on which a vehicle ends its move but can't stand. On terrain that it can't enter, a stopped vehicle is still destroyed.

dkeeton is credited for the ts-patches change this follows.
