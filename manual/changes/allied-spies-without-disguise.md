---
title: Fix allies seeing disguised infantry in its disguise
category: fix
release: 0.3.0
targets:
- type: key
  id: Disguised
  effect: changed
- type: system
  id: capture
  effect: changed
credit:
- ZivDero
---

Allies of the owner now see what [disguised infantry](/systems/capture/#disguise) really is, with its real name and the color of its owner, even on the radar. Before, only the owner did.
