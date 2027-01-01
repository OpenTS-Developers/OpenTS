---
title: Fix RandomRate only working with the higher rate first
category: fix
release: 0.3.0
targets:
- type: key
  id: RandomRate
  effect: changed
- type: system
  id: animations
  effect: changed
credit:
- ZivDero
- CCHyper
- tomsons26
---

With the lower rate first, such as `RandomRate=220,600`, all animations played at the higher rate. The order of the two values in [`RandomRate`](/keys/randomrate/) no longer matters. Existing animations with this order, such as debris, now play at different speeds.

CCHyper and tomsons26 are credited for the Vinifera fix that this follows.
