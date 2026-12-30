---
title: Fix the AI not building defenses that need a WallTower it already has
category: fix
release: 0.2.0
targets:
- type: key
  id: WallTower
  effect: changed
- type: key
  id: AIWallTowers
  effect: changed
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero]
---

If the AI had a tower of the type in [`WallTower`](/keys/walltower/), but this type wasn't in the [`AIWallTowers`](/keys/aiwalltowers/) of the side that its country belongs to, the tower didn't count as a prerequisite. The AI then never chose a base defense that needs this tower. Now the tower counts.
