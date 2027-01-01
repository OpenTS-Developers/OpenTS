---
title: SkipScore in a map also works in skirmish and multiplayer
category: fix
release: 0.3.0
targets:
- type: key
  id: SkipScore
  effect: changed
- type: system
  id: multiplayer-score-screen
  effect: changed
credit:
- ZivDero
- CCHyper
---

With [`SkipScore=yes`](/keys/skipscore/) in a map, there is no [score screen](/systems/leaving-a-match/#score-screen) after a skirmish or multiplayer match either. Before, only missions used the setting.

CCHyper is credited for the Vinifera fix that this follows.
