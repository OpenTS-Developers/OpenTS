---
title: Stop flagging a newly placed factory as primary
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A newly placed factory no longer becomes its house's primary factory on its own. Before, it was flagged primary whenever its house owned more than one structure of the BuildingType listed eighth in `[BuildingTypes]`, and no other factory lost the flag, so a house could end up with several primaries for one production slot. A factory is now primary only after a player sets it, and a house with no primary releases objects through the last factory that qualifies.
