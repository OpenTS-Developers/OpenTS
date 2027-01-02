---
title: Fix the AI not finding places for its buildings in missions
category: fix
release: 0.3.0
targets:
- type: system
  id: ai-base-building
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

If the Construction Yard of an AI house was on the map from the start, the AI tried to place buildings in the middle of its base when their [cell in the base plan](/systems/ai-base-building/#base-plans-in-maps) was `0,0` or blocked. There is usually another building there, so it couldn't place them. Only the trigger action [Auto Base Building...](/mapping/actions/taction-base-building/) prevented this.

JoyfulShush is credited for the Vinifera fix that this follows.
