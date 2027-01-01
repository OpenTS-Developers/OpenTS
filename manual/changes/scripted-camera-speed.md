---
title: Fix the view staying on a followed unit when a trigger or team moves it
category: fix
release: 0.3.0
targets:
- type: action
  id: TACTION_CENTER_VIEWPOINT
  effect: changed
- type: mission
  id: TMISSION_CENTER_VIEWPOINT
  effect: changed
- type: enum
  id: ScrollSpeedType
  effect: changed
- type: command
  id: Follow
  effect: changed
credit:
- ZivDero
- Rampastring
---

While the view [followed](/commands/follow/) a unit, [Center Camera at Waypoint...](/mapping/actions/taction-center-viewpoint/) and [Center view on team](/mapping/missions/tmission-center-viewpoint/) couldn't move it away. Now they end the following.

With a negative [speed](/reference/enums/camera-speed/), such as `-1`, the view now jumps there immediately. With a speed above `4`, nothing happens. Before, both could move the view at any speed or not at all.

Rampastring is credited for the Vinifera fix that this follows.
