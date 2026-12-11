---
title: Give passengers escaping a destroyed transport its facing and orders
category: fix
release: 0.2.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

A passenger that escapes a destroyed vehicle transport now faces the way the transport faced instead of north, and lands on the ground under a transport that was in the air. A computer player's escaped passenger joins the transport's team, or hunts if the transport was on no team; it used to stand where it landed.
