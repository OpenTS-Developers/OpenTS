---
title: Fix unloaded passengers blocking the exit for the next one
category: fix
release: 0.2.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

Passengers that got out of a vehicle stopped in the cell next to it. Now they move on by one more cell, so that the next one can get out. The vehicle prefers a side where both cells are free. If there is none, the passengers still stop next to it.

Versions with and without this change place passengers differently. Together in one network game, they go out of sync, and recordings from one don't play correctly in the other.
