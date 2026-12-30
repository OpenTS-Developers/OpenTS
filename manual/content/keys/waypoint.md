---
key: Waypoint
summary: The waypoint near which reinforcements enter the map, as letters.
section: ai-team-production#teamtypes
see_also: [House, TaskForce, Recruiter]
when_omitted:
  kind: value
  value: none
---

The letters are `A` to `Z` for waypoints `0` to `25`, then `AA`, `AB` and so on. `AVLG` is waypoint `32766`, the last one the game accepts. A number, a label with a character other than a letter, or a label after `AVLG` names no waypoint.

Reinforcements normally come from the edge of the map that is nearest to the waypoint. They don't go to the waypoint itself. For that, their script needs [Move to waypoint](/mapping/missions/tmission-move/). If the team isn't a reinforcement, the main effect is that it prefers to [recruit](/systems/ai-team-production/#recruiting) units that are near the waypoint.

Don't set a `Waypoint` that isn't placed on the map, including in `ai.ini`, or the game can crash when it uses that team.
