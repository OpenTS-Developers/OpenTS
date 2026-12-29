---
title: Fix Reshroud Map hiding the map from observers
category: fix
release: 0.2.0
targets:
- type: action
  id: TACTION_RESHROUD
  effect: changed
- type: mission
  id: TMISSION_RESHROUD
  effect: changed
- type: system
  id: observers
  effect: changed
credit: [ZivDero]
---

The trigger action [Reshroud Map](/mapping/actions/taction-reshroud/) and the [team mission](/mapping/missions/tmission-reshroud/) with the same name also covered the map for [observers](/systems/observers/), who then saw only shroud until the map was revealed again. Now they have no effect on observers, or on defeated players in a match without [coach mode](/systems/observers/#coach-mode).
