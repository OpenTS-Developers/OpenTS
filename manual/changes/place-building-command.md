---
title: Add a hotkey that picks up a finished building so that the player can place it
category: feature
release: 0.1.0
targets:
- type: command
  id: ManualPlace
  effect: added
credit: [CCHyper, ZivDero]
---

With [Place Building](/commands/manualplace/), players no longer have to click on the cameo of a finished building again after they have stopped placing it. The hotkey is under "Interface" in the keyboard options and has no key at first.

It has no effect if:

- no building is finished
- the finished item isn't a building
- the player is already placing this building

If the player is choosing the target of a superweapon, this is canceled.
