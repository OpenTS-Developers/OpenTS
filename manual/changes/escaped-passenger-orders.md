---
title: Fix passengers of a destroyed vehicle standing still and facing north
category: fix
release: 0.2.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

Passengers that [get out of a destroyed vehicle](/systems/transports/#losing-a-transport) now face in the same direction as the vehicle did, and land on the ground if it was in the air.

Passengers of the AI used to stand still where they landed. Now they join the transport's team if the team has room for them. If the transport wasn't in a team, they switch to the `Hunt` mission.
