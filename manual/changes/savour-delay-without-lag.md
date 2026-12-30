---
title: Fix network games ending later with a slow connection
category: fix
release: 0.3.0
targets:
- type: key
  id: SavourDelay
  effect: changed
credit:
- ZivDero
---

With a slow connection, it could take longer than [`SavourDelay`](/keys/savourdelay/) until a multiplayer game ended after somebody had won or lost, or until the units and buildings of a defeated player were destroyed. Now it takes the same time with every connection. This was never a problem in skirmish.
