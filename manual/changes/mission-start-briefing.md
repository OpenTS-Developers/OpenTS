---
title: Missions without a briefing movie start with the text of the briefing
category: feature
release: 0.2.0
targets:
- type: key
  id: Brief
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

If [`Brief`](/keys/brief/) in `[Basic]` doesn't set a movie, or the file of the movie is missing, a campaign mission now starts with the [text of the briefing](/systems/campaign-progression/#briefing-text). It is the same screen that Restate Briefing in the options menu opens during the mission. The track from `Theme` in the map plays with it.

The screen doesn't appear when the player restarts the mission or plays it again after a loss.
