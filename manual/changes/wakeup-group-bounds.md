---
title: Fix unpredictable results of Wakeup group on maps with buildings
category: fix
release: 0.2.0
targets:
- type: action
  id: TACTION_WAKEUP_GROUP
  effect: changed
credit: [ZivDero, CCHyper, tomsons26]
---

On a map with buildings, the action [Wakeup group...](/mapping/actions/taction-wakeup-group/) read data outside of the list of units, so its result was unpredictable. Now it only checks the infantry, vehicles and aircraft on the map. On maps without buildings, nothing changes.

CCHyper and tomsons26 are credited for the Vinifera fix that this follows.
