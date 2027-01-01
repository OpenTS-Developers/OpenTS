---
key: Group
scope: teamtype
label: Team types
summary: The team only recruits units of this group.
section: ai-team-production#groups
see_also: [Recruiter]
when_omitted:
  kind: value
  value: "-1"
  note: Uses the `Group` of the TaskForce.
---

Units keep the group when the team disbands, so teams with another group can't recruit them anymore. This includes `-2`: units that were in a team with `Group=-2` can only join teams that recruit from all groups.

This group has nothing to do with the control groups of players. But it is the one that the actions [Set Group ID](/mapping/actions/taction-set-group-id/) and [Wakeup group](/mapping/actions/taction-wakeup-group/) use.
