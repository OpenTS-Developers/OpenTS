---
key: AITriggerFailureWeightDelta
summary: Added to the weight of an AI trigger after a failure, so it is normally negative.
section: ai-team-production#weights
see_also: [AITriggerSuccessWeightDelta, AITriggerTrackRecordCoefficient]
when_omitted:
  kind: value
  value: "-1"
---

If the AI trigger had more failures than successes before, its weight also goes down by half of the difference, multiplied by [`AITriggerTrackRecordCoefficient`](/keys/aitriggertrackrecordcoefficient/). If you set `AITriggerFailureWeightDelta` to `0`, only this second part counts.
