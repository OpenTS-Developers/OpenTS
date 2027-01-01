---
key: MaximumAIDefensiveTeams
summary: With more defensive teams than this, the AI stops using its defensive AI triggers.
section: ai-team-production#defensive-teams
see_also: [MinimumAIDefensiveTeams, TotalAITeamCap, IsBaseDefense]
when_omitted:
  kind: value
  value: ""
  note: The game can crash or use random values.
---

Set three values, for the hard, normal and easy AI.

The AI only stops when it has more teams than this. So with `2` it can get three defensive teams, or four if an AI trigger has two TeamTypes. Teams above the maximum aren't disbanded.

With `-1`, the AI never uses defensive AI triggers. Then also set [`UseMinDefenseRule=no`](/keys/usemindefenserule/), or it may wait for its defensive teams forever and never attack.
