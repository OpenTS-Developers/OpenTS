---
key: MinimumAIDefensiveTeams
summary: Number of defensive teams that the AI needs before it creates any others from AI triggers.
section: ai-team-production#defensive-teams
see_also: [UseMinDefenseRule, MaximumAIDefensiveTeams, IsBaseDefense]
when_omitted:
  kind: value
  value: ""
  note: The game can crash or use random values.
---

Set three values, for the hard, normal and easy AI. With `0`, the AI can attack without any defensive teams.

Each value has to be lower than the one in [`TotalAITeamCap`](/keys/totalaiteamcap/) and not higher than the one in [`MaximumAIDefensiveTeams`](/keys/maximumaidefensiveteams/), or the AI may never attack. With [`UseMinDefenseRule=no`](/keys/usemindefenserule/), the setting has no effect.
