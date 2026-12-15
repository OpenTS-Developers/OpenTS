---
key: LeadershipRating
summary: How strongly a member of this type is preferred as the leader of its team.
see_also: [PatrolScan, OnlyTargetHouseEnemy, "system:ai-team-execution"]
when_omitted:
  kind: value
  value: "5"
---

```ini title="rules.ini"
[MYTANK]             ; example UnitType that should lead the teams it joins
LeadershipRating=8
```

A team's leader is the member with the highest `LeadershipRating` among those that can lead. Several team missions act through the leader alone: it picks the team's target on an Attack mission and on a patrol scan, using its position and weapons. [The team leader](/systems/ai-team-execution/#the-team-leader) lists which members can lead, the tie rule, and every mission that uses the leader.

Of the members that can lead, the most recently joined wins a tie. Negative values are accepted and rank below `0`.

The key is read for every infantry, vehicle, aircraft and structure type. Only infantry, vehicles and aircraft join teams, so it has no effect on a structure.
