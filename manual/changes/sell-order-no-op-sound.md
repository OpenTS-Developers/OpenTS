---
title: Fix the click sound when selling a building that is already being sold
category: fix
release: 0.3.0
targets:
- type: key
  id: GenericClick
  effect: changed
credit:
- JoyfulShush
---

A sell order for a building that was already being sold still played the [`GenericClick`](/keys/genericclick/) sound. Now it plays no sound.
