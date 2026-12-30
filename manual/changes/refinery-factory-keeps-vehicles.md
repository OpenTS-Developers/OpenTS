---
title: Fix the loss of vehicles built in a refinery that is also a vehicle factory
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

If a refinery or a building for veins also had `Factory=UnitType`, each vehicle that it built appeared next to it and was then removed and refunded. Now the player gets the vehicle.
