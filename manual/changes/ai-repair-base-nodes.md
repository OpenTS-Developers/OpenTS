---
title: Let campaign computers repair structures they place
category: feature
release: 0.3.0
targets:
- type: key
  id: AIRepairBaseNodes
  effect: added
- type: system
  id: repair
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
---

`AIRepairBaseNodes=yes` in `[AI]` lets computer houses in a campaign flag the structures they place during play for repair, so the repair routine can start on them. This includes structures a trigger action places normally, but not its forced placement. At the default `no`, those structures stay unflagged, and outside a campaign the key changes nothing.
