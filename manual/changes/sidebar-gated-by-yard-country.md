---
title: Fix buildings on the sidebar that none of the player's Construction Yards can build
category: fix
release: 0.2.0
targets:
- type: system
  id: production
  effect: changed
credit: [ZivDero, AlexB]
---

A building with several countries in `Owner` appeared on the sidebar even if no Construction Yard of the player could build it. Now it only appears if one of them [belongs to the right country](/systems/production/#owners). With [`MultiMCV=yes`](/keys/multimcv/), this isn't checked.

AlexB is credited for the ts-patches patch that first checked the Construction Yard for every building.
