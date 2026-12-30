---
title: Allow clients to turn off the score screen after a match
category: feature
release: 0.2.0
targets:
- type: format
  id: spawn-ini
  effect: changed
- type: system
  id: multiplayer-score-screen
  effect: added
credit:
- ZivDero
- Rampastring
- CCHyper
---

With `SkipScoreScreen=yes` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/#display), there is no [score screen](/systems/leaving-a-match/#score-screen) after a skirmish or multiplayer match. The movie at the end still plays if `PlayMoviesInMultiplayer=yes` turns movies on. [`SkipScore`](/keys/skipscore/) in a map still only works in missions.
