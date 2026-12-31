---
title: Allow clients to make all MCVs deploy at the start of a match
category: feature
release: 0.2.0
targets:
- type: system
  id: starting-forces
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
breaking: false
credit:
- ZivDero
- Rampastring
- CCHyper
- tomsons26
---

With `AutoDeployMCV=yes` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/#game-options), the MCVs of all players and the AI deploy when the match begins, if Bases is turned on. An MCV without enough room for its Construction Yard doesn't deploy.

Rampastring wrote the ts-patches patch that this is based on, and CCHyper and tomsons26 the option in Vinifera.
