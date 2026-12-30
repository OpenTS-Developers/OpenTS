---
title: Fix campaigns with undefined difficulty after a wrong value in sun.ini
category: fix
release: 0.2.0
targets:
- type: key
  id: Difficulty
  effect: changed
credit: [ZivDero]
---

If [`Difficulty`](/keys/difficulty/) in `sun.ini` was set to `3` or `4` by hand, campaign missions ran with undefined [difficulty settings](/systems/difficulty/) for the player and the AI. Now every value above `2` means Hard. A difficulty that is chosen in the game was never affected.
