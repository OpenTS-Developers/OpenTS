---
title: Allow each country to start with its own MCV
category: feature
release: 0.2.0
targets:
- type: key
  id: BaseUnit
  effect: changed
- type: system
  id: starting-forces
  effect: changed
credit: [ZivDero, CCHyper]
---

[`BaseUnit`](/keys/baseunit/) in `[General]` of `rules.ini` can now be a list of vehicles. Everyone starts with the first one that has their country in its `Owner`, or with the first one in the list if there is none. Before, all countries started with the same MCV. A single vehicle still works as before.

If the list is empty, everyone now starts without an MCV. Before, the game crashed before the match started.

CCHyper wrote the list for this setting in Vinifera that this is based on.
