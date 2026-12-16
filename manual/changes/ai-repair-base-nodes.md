---
title: Automatic repair for structures built by the campaign AI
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

Set `AIRepairBaseNodes=yes` in `[AI]` to let computer houses automatically repair structures they build during a campaign, including those outside their base plans. Structures already on the map keep their individual repair settings.
