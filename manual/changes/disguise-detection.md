---
title: Allow units, or the whole AI, to attack disguised infantry automatically
category: feature
release: 0.1.0
targets:
- type: key
  id: DetectDisguise
  effect: added
- type: key
  id: AIDetectDisguise
  effect: added
- type: key
  id: Disguised
  effect: changed
- type: system
  id: target-selection
  effect: changed
credit: [ZivDero]
---

Units and buildings with [`DetectDisguise=yes`](/keys/detectdisguise/) now choose disguised infantry as a target like any other infantry. [`AIDetectDisguise=yes`](/keys/aidetectdisguise/) in `[AI]` does the same for all units and buildings of the AI.

Before, no unit attacked disguised infantry automatically, not even infantry with `Doggie=yes`. `Doggie=yes` alone still isn't enough for this.
