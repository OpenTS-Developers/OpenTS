---
title: Fix the campaign going on with the wrong mission after a launched one
category: fix
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
- type: format
  id: launch-request
  effect: changed
- type: system
  id: campaign-progression
  effect: changed
credit:
- ZivDero
---

When a launcher started a later mission of a campaign and the player won it, the game offered the missions that follow the first one, or showed "Unable to initiate Map Selection!" and went back to the first mission. Now the [missions that follow the launched one](/formats/spawn-ini/#campaign-missions) are next.

The game now ends if there is no next mission and the launch file doesn't name a campaign. Saved games from missions that were started this way in an earlier version still go on with the wrong mission.
