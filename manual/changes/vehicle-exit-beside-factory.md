---
title: Place vehicles beside a factory without WeaponsFactory
category: feature
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: WeaponsFactory
  effect: changed
credit:
- ZivDero
---

A `Factory=UnitType` structure with `WeaponsFactory=no` now places each vehicle on a free cell beside its footprint that the vehicle can stand on, starting on the side facing the rally point, and the vehicle then heads for the rally point. When no cell is free, the vehicle stays finished and leaves as soon as one is free, for a player too, instead of the order being canceled and refunded. Every vehicle factory in the game's rules sets `WeaponsFactory=yes`, so the change affects only modified rules.
