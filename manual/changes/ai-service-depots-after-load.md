---
title: Fix the AI not repairing its vehicles after loading a save
category: fix
release: 0.3.0
targets:
- type: system
  id: repair
  effect: changed
credit:
- EJ
---

After loading, the AI only sent damaged vehicles to [service depots](/systems/repair/#service-depots) that were built later. Now it uses the ones from the save too.
