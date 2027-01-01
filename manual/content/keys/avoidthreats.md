---
key: AvoidThreats
summary: Makes the units of the team avoid areas with dangerous enemies on their way.
section: ai-team-production#teams-under-attack
see_also: [ThreatAvoidanceCoefficient]
when_omitted:
  kind: value
  value: "no"
---

All units of the team use a [`ThreatAvoidanceCoefficient`](/keys/threatavoidancecoefficient/) of `1` instead of their own value, even if theirs is higher. This changes the route they take, but not their targets.
