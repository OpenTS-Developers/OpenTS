---
title: Fix aircraft forgetting move orders that they get during an ion storm
category: fix
release: 0.3.0
targets:
- type: system
  id: ion-storms
  effect: changed
credit:
- JoyfulShush
---

If an aircraft on the ground got a move order during an [ion storm](/systems/ion-storms/#units), it ignored it and stayed there until it got another one. Now it takes off and carries out the order when it works again after the storm.
