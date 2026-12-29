---
title: Fix a crash with fewer than two sounds in CreditTicks
category: fix
release: 0.2.0
targets:
- type: key
  id: CreditTicks
  effect: changed
credit: [ZivDero, CCHyper]
---

If [`CreditTicks`](/keys/creditticks/) had fewer than two valid sounds, the game crashed or played a wrong sound when the player's money changed. Now a single sound is only played while the money goes up, and without any, the money counts silently.

CCHyper is credited for the fix in Vinifera, which this one is based on.
