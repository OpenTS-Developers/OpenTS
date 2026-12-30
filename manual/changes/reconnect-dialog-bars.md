---
title: Fix the second player's connection bar appearing in the first player's box
category: fix
release: 0.2.0
targets:
- type: system
  id: reconnect-dialog
  effect: changed
credit:
- ZivDero
---

In the window that opens when a [connection is interrupted](/systems/reconnect-dialog/#connection-bars), the box of the second player was empty. Now each player's bar is in their own box.
