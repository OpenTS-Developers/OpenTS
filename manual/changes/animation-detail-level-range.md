---
title: Fix animations with a DetailLevel above 2 never appearing
category: fix
release: 0.3.0
targets:
- type: key
  id: DetailLevel
  effect: changed
credit:
- ZivDero
- CCHyper
- tomsons26
---

The detail setting of the player is `2` at most, so an animation with a higher [`DetailLevel`](/keys/detaillevel/#scope-animtype) was always hidden. Values above `2` now work like `2`.

CCHyper and tomsons26 are credited for the Vinifera fix that this follows.
