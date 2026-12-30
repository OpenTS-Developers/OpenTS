---
title: Fix scripts getting stuck at the Go Berzerk mission
category: fix
release: 0.1.0
targets:
- type: mission
  id: TMISSION_BERZERK
  effect: changed
credit: [ZivDero, tomsons26]
---

The team mission [Go Berzerk](/mapping/missions/tmission-berzerk/) now makes the infantry of the team go berserk, and the team goes on with the next line of its script. Before, it did nothing, and the team never got to the rest of the script.
