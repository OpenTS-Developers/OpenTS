---
title: Objects drop targets they may no longer fire at on any mission
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: system
  id: cloaking
  effect: changed
credit:
- Derflammenwerfer
---

An object outside Guard used to keep a target it could no longer fire at, such as one that had cloaked or burrowed underground, even when a player had ordered the attack, so it held fire instead of looking for another target. It now rechecks its target every 30 frames and drops one it may no longer fire at, on any mission except capture, sabotage and unload. A target it merely cannot fire at yet, because it is reloading or facing the wrong way, is kept.
