---
title: Fix local variables keeping their value in the next mission
category: fix
release: 0.3.0
targets:
- type: event
  id: TEVENT_LOCAL_SET
  effect: changed
- type: event
  id: TEVENT_LOCAL_CLEAR
  effect: changed
credit:
- ZivDero
---

A local variable without a start value in the map still had its value from the previous mission, or from an earlier attempt at the same one. Now it is [clear at the start](/systems/trigger-springing/#variables), and so are variables that the map doesn't declare.
