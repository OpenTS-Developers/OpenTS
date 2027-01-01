---
key: LeadershipRating
summary: The unit with the highest value leads its team and chooses the targets.
section: ai-team-production#choosing-targets
see_also: [PatrolScan, OnlyTargetHouseEnemy]
when_omitted:
  kind: value
  value: "5"
---

If several units have the highest value, the one that joined the team last normally leads. Negative numbers work too, for units that should only lead if there is no other.

If the leader is destroyed, the unit with the next highest value takes over.
