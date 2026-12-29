---
title: Let warheads leave scorch marks, craters and animations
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
credit: [mvdhout1992, ZivDero]
---

A warhead in `rules.ini` can now leave a scorch mark or a crater on the cells its blast affects, with `ScorchChance=` and `CraterChance=`, and start an animation there with `CellAnimChance=` and `CellAnim=`. With `CellSpread=`, every cell in the radius has its own chance, and `ScorchPercentAtMax=`, `CraterPercentAtMax=` and `CellAnimPercentAtMax=` set how much of that chance is left at the edge.

ZivDero is credited for the Vinifera feature the settings follow.
