---
key: DissolveUnfilledTeamDelay
summary: How long after its creation an incomplete team without units disbands, in frames.
section: ai-team-production#building-units-for-teams
when_omitted:
  kind: value
  value: "5000"
---

Set it higher than the time that the AI needs to build a first unit. With `0`, most new teams disband immediately, and each of them counts as a [failure](/systems/ai-team-production/#weights) of its AI trigger.

In missions, it has no effect: the team waits until it gets its units.
