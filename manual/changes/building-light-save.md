---
title: Fix lights of buildings that remained on the map after loading a save
category: fix
release: 0.3.0
targets: []
credit:
- ZivDero
---

In a loaded game, the [light](/systems/lighting/#building-lights) of a building remained on the map when the building was sold, destroyed, undeployed or switched off. Some buildings that weren't finished when the game was saved got a second light. Now the lights work as in a game that was never saved.
