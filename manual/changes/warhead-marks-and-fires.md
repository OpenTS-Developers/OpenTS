---
title: Allow warheads to leave scorch marks, craters and fires
category: feature
release: 0.3.0
targets:
- type: key
  id: ScorchChance
  effect: added
- type: key
  id: ScorchPercentAtMax
  effect: added
- type: key
  id: CraterChance
  effect: added
- type: key
  id: CraterPercentAtMax
  effect: added
- type: key
  id: CellAnimChance
  effect: added
- type: key
  id: CellAnimPercentAtMax
  effect: added
- type: key
  id: CellAnim
  scope: warheadtype
  effect: added
- type: system
  id: warheads
  effect: changed
- type: system
  id: terrain
  effect: changed
credit:
- ZivDero
---

A warhead can now leave [scorch marks, craters and animations](/systems/warheads/#marks-and-fires), such as fires, in all cells that its explosion hits. It no longer needs an explosion animation with `Scorch=yes` or `Crater=yes` for this.
