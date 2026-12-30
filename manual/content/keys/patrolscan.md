---
key: PatrolScan
summary: How often a team on patrol looks for enemies, in minutes at 15 fps.
section: ai-team-production#choosing-targets
see_also: [LeadershipRating, "system:target-selection"]
when_omitted:
  kind: value
  value: ".016"
---

:::danger
Set it to at least `.0012`, or the game crashes when a team patrols.
:::

With a higher value, the team notices enemies later and can drive past them. Only the mission [Patrol to waypoint](/mapping/missions/tmission-patrol/) uses this setting.
