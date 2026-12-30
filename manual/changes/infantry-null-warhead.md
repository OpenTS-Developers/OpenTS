---
title: Fix errors when infantry is damaged without a warhead
category: fix
release: 0.1.0
targets:
- type: system
  id: destruction-and-debris
  effect: changed
credit: [ZivDero]
---

The game no longer tries to use the settings of a missing warhead. Normal damage without a warhead now has no effect on infantry, and damage that can't be reduced has its full value. If this kills the infantry, it disappears without a special [death animation](/systems/destruction-and-debris/#infantry-deaths). `ProneDamage` and webs only work with a warhead.
