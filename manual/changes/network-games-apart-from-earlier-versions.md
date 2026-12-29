---
title: Version 0.3.0 can't play multiplayer games with earlier versions
category: internal
release: 0.3.0
targets:
- type: system
  id: network-synchronization
  effect: changed
breaking: true
migration:
- Update OpenTS to this version for all players in a multiplayer game.
credit:
- ZivDero
---

LAN games of the other version aren't in the list. If a client starts a match with both versions, the computers never connect.
