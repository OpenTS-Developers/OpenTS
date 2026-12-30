---
title: Restarting a mission now uses the map as it was at the start
category: fix
release: 0.3.0
targets:
- type: system
  id: campaign-progression
  effect: changed
- type: format
  id: opents-ini
  effect: changed
credit:
- ZivDero
---

When a player restarted a mission or played it again after a loss, the game read the map file again, so changes to the file were used. It only used the version from the start of the mission with [`CarryScenarioFile=yes`](/formats/opents-ini/#saved-games). Now it does so without this setting too. To [test a change](/systems/campaign-progression/#testing), leave the mission and start it again.

With `CarryScenarioFile=yes`, a new game no longer uses the old version of a map from an earlier game with the same file name.
