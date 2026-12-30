---
title: Fix chain reactions of Tiberium with Power=0
category: fix
release: 0.1.0
targets:
- type: key
  id: Power
  scope: tiberium
  effect: changed
credit: [ZivDero]
---

If Tiberium with [`Power=0`](/keys/power/#scope-tiberium) has a [chain reaction](/systems/tiberium/#chain-reactions), it now loses growth stages and can set off the cells around it, without an explosion animation and without damage. Before, the game tried to play an animation that didn't exist.
