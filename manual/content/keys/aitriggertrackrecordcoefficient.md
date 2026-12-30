---
key: AITriggerTrackRecordCoefficient
summary: How much the earlier failures of an AI trigger count when it fails again.
section: ai-team-production#weights
see_also: [AITriggerFailureWeightDelta, AITriggerSuccessWeightDelta]
when_omitted:
  kind: value
  value: "1"
---

With `0`, every failure only changes the weight by [`AITriggerFailureWeightDelta`](/keys/aitriggerfailureweightdelta/). With `2`, earlier failures count twice as much as with the default.

It has no effect when the AI trigger succeeds.
