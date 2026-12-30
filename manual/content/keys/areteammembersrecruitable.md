---
key: AreTeamMembersRecruitable
summary: Teams with Autocreate=yes can recruit the units of this team later.
section: ai-team-production#recruiting
see_also: [Autocreate, Priority]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, teams from AI triggers can't recruit a unit that has joined this team, even after the team has disbanded. The AI also doesn't call it to [defend its base](/systems/base-attacked/). This only changes when the unit joins another team, such as one with [`Autocreate=no`](/keys/autocreate/).

The AI still counts these units when it decides what to build. So it may not build new ones of the same type, and its other teams stay incomplete. The same can happen with units of another [group](/keys/group/#scope-teamtype).
