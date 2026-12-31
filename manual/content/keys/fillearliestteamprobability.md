---
key: FillEarliestTeamProbability
summary: Chance that the AI builds the next unit for its oldest incomplete team, in percent.
section: ai-team-production#building-units-for-teams
when_omitted:
  kind: value
  value: ""
  note: The game can crash or use random values.
---

Set three values, for the hard, normal and easy AI.

With `100`, the AI always builds for the oldest team first, separately for infantry, vehicles and aircraft. Otherwise it sometimes builds a unit for another team, so with a low value many teams stay incomplete for longer.
