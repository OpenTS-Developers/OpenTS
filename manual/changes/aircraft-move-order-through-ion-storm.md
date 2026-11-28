---
title: Keep a grounded aircraft's move order through an ion storm
category: fix
release: 0.3.0
targets:
- type: system
  id: ion-storms
  effect: changed
credit:
- JoyfulShush
---

An aircraft other than a carryall dropped a move order given while an ion storm held it on the ground, and stayed where it was until ordered again. The order now stays with the aircraft, which takes off and carries it out once its power returns.
