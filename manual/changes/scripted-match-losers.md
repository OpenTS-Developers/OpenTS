---
title: Fix losers of a scripted match being shown as winners
category: fix
release: 0.3.0
targets:
- type: action
  id: TACTION_WIN
  effect: changed
- type: action
  id: TACTION_LOSE
  effect: changed
- type: system
  id: leaving-a-match
  effect: changed
credit:
- ZivDero
- Rampastring
---

When the action [Winner is...](/mapping/actions/taction-win/) or [Loser is...](/mapping/actions/taction-lose/) ended a skirmish or multiplayer match, the score screen treated everyone as undefeated. Now the losers count as defeated.

Rampastring is credited for the Vinifera fix that this follows.
