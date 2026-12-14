---
title: Offer each tag on a house list once per frame
category: fix
release: 0.3.0
targets:
- type: system
  id: trigger-springing
  effect: changed
credit: [ZivDero]
---

A persistent tag on a house list no longer hangs the game. When such a tag fired and was not first on the list, the list offered it again at once, so a trigger that stayed satisfied fired without end within one frame. Each tag on a house list is now offered once per frame, so a persistent tag whose trigger stays satisfied fires it once per frame from that list.

A volatile tag that fires no longer makes the tag after it on a house list miss its offer. In the pass made every frame this happened when the fired tag was first on the list, and when the house's base was attacked it happened wherever the fired tag stood.
