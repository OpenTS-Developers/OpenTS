---
title: Fix the Tiberium fields of players being at the wrong start positions on random maps
category: fix
release: 0.2.0
targets:
- type: key
  id: TiberiumLayout
  effect: changed
credit: [ZivDero]
---

On a random map, each player has an extra Tiberium field at the start position. In OpenTS 0.1.0, these fields were at the start position of the next player, so the first player had none. The field of the last player grew from the cell 0,0. (A Debug build stopped with an assertion instead.) Now each field is at the start position of its player.
