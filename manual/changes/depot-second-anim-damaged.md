---
title: Fix damaged service depots playing an undamaged animation during repairs
category: fix
release: 0.2.0
targets:
- type: key
  id: SpecialAnimTwoDamaged
  effect: changed
credit: [ZivDero]
---

At yellow health or below, a service depot still started the second animation of a repair with `SpecialAnimTwo`. Now it uses [`SpecialAnimTwoDamaged`](/keys/specialanimtwodamaged/), or `SpecialAnimTwo` if this isn't set.
