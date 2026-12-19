---
title: Allow campaign aircraft to fire from shrouded cells
category: fix
release: 0.3.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit:
- Rampastring
---

In campaign, a non-strafing aircraft could get stuck in mid-air when trying to attack a target that was surrounded by shroud, because aircraft were not allowed to consider shrouded cells as valid origin cells for attacking. This restriction is now removed.