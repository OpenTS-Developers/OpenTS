---
title: Fix the AI only recognizing the first two war factories in BuildWeapons
category: fix
release: 0.2.0
targets:
- type: key
  id: BuildWeapons
  effect: changed
credit: [ZivDero, AlexB]
---

When an AI with a refinery [sells its base to raise money](/systems/ai-base-building/#selling-and-rebuilding), it needs a war factory to replace its harvester. Now every building in [`BuildWeapons`](/keys/buildweapons/) counts as one. Before, only the first two did, so an AI with another war factory sold buildings until it could pay for a new refinery instead. With only one building in the list, the game could crash.

AlexB is credited for the ts-patches bundle that was the first to use the whole lists.
