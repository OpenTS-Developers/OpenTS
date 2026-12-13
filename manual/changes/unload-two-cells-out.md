---
title: Send unloaded passengers one cell clear of the transport
category: fix
release: 0.2.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

A passenger unloading from a vehicle transport used to stop in the cell next to the transport. It now prefers an exit cell whose next cell outward is also open, and moves on into that cell so the exit stays free for the passenger after it; with no such exit it still stops next to the transport. Builds on either side of this change place passengers differently and desynchronize in a network game or replay.
