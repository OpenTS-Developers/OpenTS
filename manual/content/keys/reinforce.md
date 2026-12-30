---
key: Reinforce
summary: The team gets new units for the ones that it has lost.
section: ai-team-production#replacing-losses
see_also: [Max]
when_omitted:
  kind: value
  value: "no"
---

A team of only two units already returns to its base after the first loss.

Don't use it for teams of a player. They can't recruit after their start, so a team from [Create Team](/mapping/actions/taction-create-team/) that has lost most of its units would stop forever.

Teams from the reinforcement actions don't wait for new units. When only a third is left, they start their script again with the units that they have.
