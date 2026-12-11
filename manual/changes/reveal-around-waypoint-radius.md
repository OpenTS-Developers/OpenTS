---
title: Set the reveal radius per waypoint action
category: feature
release: 0.3.0
targets:
- type: action
  id: TACTION_REVEAL_SOME
  effect: changed
credit:
- JoyfulShush
---

Each **Reveal around waypoint** action can set a radius and skip the height test. A radius of `0` or less still uses `RevealTriggerRadius`.
