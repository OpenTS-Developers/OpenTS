---
key: UseMinDefenseRule
summary: The AI needs a minimum number of defensive teams before it creates any others from AI triggers.
section: ai-team-production#defensive-teams
see_also: [MinimumAIDefensiveTeams, IsBaseDefense]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, [`MinimumAIDefensiveTeams`](/keys/minimumaidefensiveteams/) has no effect, and the AI can attack without any defensive teams. But as long as it has no enemy, it still only uses defensive AI triggers.
