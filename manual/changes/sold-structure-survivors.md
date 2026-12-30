---
title: Fix a crash and a hang when a building with survivors is sold
category: fix
release: 0.3.0
targets:
- type: system
  id: capture
  effect: changed
credit: [ZivDero]
---

Selling a building could crash the game if the infantry type of a [survivor](/systems/destruction-and-debris/#survivor-types) wasn't set, or hang it while it was choosing a survivor after an engineer. Now the game tries to choose someone else, and if that fails, this survivor doesn't get out.
