---
key: TeamDelays
summary: How long the AI waits between two checks of its AI triggers, in frames.
section: ai-team-production#ai-triggers
when_omitted:
  kind: value
  value: ""
  note: The game crashes when a map is loaded.
---

Set three values, for the hard, normal and easy AI, or the delay of an AI without a value is random. With `0`, it checks its AI triggers in every frame.

The first check of a game comes a little later, at a different time for each AI.
