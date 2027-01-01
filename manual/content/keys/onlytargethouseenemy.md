---
key: OnlyTargetHouseEnemy
summary: Limits the targets in the script of the team to the current enemy of the AI.
section: ai-team-production#choosing-targets
see_also: [Suicide, "system:base-attacked", "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

This applies to the missions [Attack](/mapping/missions/tmission-attack/), [Attack enemy building](/mapping/missions/tmission-attack-building-with-property/) and [Moveto enemy building](/mapping/missions/tmission-moveto-building-with-property/). With `no`, the last two prefer buildings belonging to the AI's enemy and only choose another player's building if the team can't reach any of the enemy's buildings.

With `yes`, the team skips these missions if the AI has no [enemy](/systems/base-attacked/#enemies). In the campaign, a house usually has none until somebody attacks it, so use `no` there.

The units can still attack other enemies on the way and fight back.
