---
title: Campaign missions show their difficulty when they start
category: feature
release: 0.2.0
targets:
- type: system
  id: difficulty
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
- Rampastring
- CCHyper
- dkeeton
---

A message at the start of a campaign mission now shows how hard it is for the player. This is the opposite of the section in `rules.ini` that the [AI uses](/systems/difficulty/): with `[Easy]` for the AI, the message says Hard, with `[Normal]` Medium, and with `[Difficult]` Easy.

Clients can replace this name with `DifficultyName` in `[Settings]` of the [launch file](/formats/spawn-ini/#campaign-missions), for example if they offer more than three difficulty levels.
