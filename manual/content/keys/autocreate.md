---
key: Autocreate
summary: Determines which of the two recruiting fields of units in a map counts for this team.
section: ai-team-production#recruiting
see_also: [AreTeamMembersRecruitable, Recruiter]
when_omitted:
  kind: value
  value: "no"
---

This setting doesn't create teams. Only [AI triggers](/systems/ai-team-production/#ai-triggers), trigger actions and scripts do that.

You only have to set it for teams from trigger actions. When the AI uses a TeamType for an AI trigger, `Autocreate` is `yes` for the rest of the game, even for teams of this type that a trigger action creates.
