---
title: 'Fix large groups ignoring orders, and network games ending with "Data Queue Overflow"'
category: fix
release: 0.1.0
targets: []
credit:
- ZivDero
---

If a player gave orders to more than 64 units at once, only the first 64 got them, and the rest didn't move. Now all selected units get their order.

In network and internet games, more than 4096 waiting orders from other players ended the match for a player with this message. There is no limit for them anymore.
