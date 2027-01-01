---
title: Allow the AI to repair the buildings that it builds during a mission
category: feature
release: 0.3.0
targets:
- type: key
  id: AIRepairBaseNodes
  effect: added
- type: system
  id: repair
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
---

With [`AIRepairBaseNodes=yes`](/keys/airepairbasenodes/) in `[AI]`, the AI also repairs buildings that it has built during a mission, even if they aren't in its base plan. For buildings that are already on the map, the [repair field](/systems/ai-base-building/#ai-building-repair) in `[Structures]` still determines this.
