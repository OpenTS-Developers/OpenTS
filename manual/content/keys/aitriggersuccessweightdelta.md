---
key: AITriggerSuccessWeightDelta
summary: Added to the weight of an AI trigger after a success.
section: ai-team-production#weights
see_also: [AITriggerFailureWeightDelta, AITriggerTrackRecordCoefficient]
when_omitted:
  kind: value
  value: "1"
---

If the AI trigger had more successes than failures before, half of the difference is added too: after 6 successes and 2 failures, the next success adds 2 more.
