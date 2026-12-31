---
title: Fix the drawing order around buildings that are 6 or more cells wide
category: fix
release: 0.3.0
targets:
- type: key
  id: ZShapePointMove
  effect: changed
credit:
- ZivDero
---

These buildings were drawn without the [depth shape](/systems/building-animations/#lighting-and-depth) of the other buildings, except under the fog of war. Now they use it like all others, so units next to them are drawn in front of or behind them by the same rules, and [`ZShapePointMove`](/keys/zshapepointmove/) works on them.
