---
key: Production
summary: The minimum IQ at which the AI builds its base and units without waiting for a trigger.
section: base-attacked#iq
see_also: [IQ, MaxIQLevels, BuildConst]
when_omitted:
  kind: value
  value: "5"
---

In a mission, a house with a lower `IQ` starts to build after one of these trigger actions:

- [Production Begins...](/mapping/actions/taction-begin-production/)
- [Auto Base Building...](/mapping/actions/taction-base-building/), which also makes its MCVs deploy automatically

The [mission of a team](/mapping/missions/tmission-begin-production/) with the name "Begin production" does the same as the first one.

This doesn't start its AI triggers. They need [AI triggers begin...](/mapping/actions/taction-begin-ai-triggers/), even with a high `IQ`.

Don't set `Production` above [`MaxIQLevels`](/keys/maxiqlevels/), or the AI may never start to build in skirmish and multiplayer.
