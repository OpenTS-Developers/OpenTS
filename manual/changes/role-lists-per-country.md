---
title: Fix the AI planning buildings that it can't build when it acts as another country
category: fix
release: 0.2.0
targets:
- type: key
  id: ActsLike
  effect: changed
- type: key
  id: HarvesterUnit
  effect: changed
- type: key
  id: BuildRefinery
  effect: changed
- type: key
  id: BuildWeapons
  effect: changed
- type: key
  id: BuildPower
  effect: changed
- type: key
  id: BuildBarracks
  effect: changed
- type: key
  id: BuildRadar
  effect: changed
- type: key
  id: BuildTech
  effect: changed
- type: key
  id: ConcreteWalls
  effect: changed
- type: key
  id: EWGates
  effect: changed
- type: key
  id: NSGates
  effect: changed
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero, AlexB]
---

In a mission, a house with [`ActsLike`](/keys/actslike/) can build what that country can build. But from the [building lists](/systems/ai-base-building/#building-lists) in `[AI]`, such as `BuildRefinery` and `BuildPower`, its AI chose the buildings of its own country, so it could plan a base that it was never able to build. Now it uses the first building in each list that has the country from `ActsLike` in its [`Owner`](/keys/owner/).

The same applies to the lists for [walls and gates](/systems/ai-base-building/#walls), and to [`HarvesterUnit`](/keys/harvesterunit/) in `[General]`. If the country can own none of the harvesters, the first one in the list is used.

AlexB is credited for the ts-patches bundle, which chooses from these lists in the same way.
