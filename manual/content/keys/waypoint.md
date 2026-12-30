---
key: Waypoint
summary: The waypoint near which reinforcements enter the map, as letters.
section: ai-team-production#teamtypes
see_also: [House, TaskForce, Recruiter]
when_omitted:
  kind: value
  value: none
---

The letters are `A` to `Z` for the waypoints 0 to 25, then `AA`, `AB` and so on. A number has no effect. Don't use anything after `CW`, because there are no more waypoints, and the units could appear anywhere.

Reinforcements normally come from the edge of the map that is nearest to the waypoint. They don't go to the waypoint itself. For that, their script needs [Move to waypoint](/mapping/missions/tmission-move/). If the team isn't a reinforcement, the main effect is that it prefers to [recruit](/systems/ai-team-production/#recruiting) units that are near the waypoint.

A TeamType in `ai.ini` can use a waypoint that only some maps have. On all other maps, the waypoint is ignored.
