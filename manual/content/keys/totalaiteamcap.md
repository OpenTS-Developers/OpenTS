---
key: TotalAITeamCap
summary: With this many teams, the AI stops creating teams from AI triggers.
section: ai-team-production#limits-for-teams
see_also: [MaximumAIDefensiveTeams, MinimumAIDefensiveTeams]
when_omitted:
  kind: value
  value: ""
  note: The game crashes as soon as an AI checks its AI triggers.
---

Set three values, for the hard, normal and easy AI, or the limit of an AI without a value is random. With `0`, the AI never uses AI triggers.

Each value has to be higher than the one in [`MinimumAIDefensiveTeams`](/keys/minimumaidefensiveteams/). Otherwise the AI only creates defensive teams, unless you set [`UseMinDefenseRule=no`](/keys/usemindefenserule/).
