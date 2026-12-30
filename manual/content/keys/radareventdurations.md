---
key: RadarEventDurations
summary: How long each type of radar event lasts, in frames.
section: radar#radar-events
see_also: [RadarEventVisibilityDurations, RadarEventSuppressionDistances]
when_omitted:
  kind: value
  value: ""
  note: The game can crash at the first radar event.
---

Set all six values, because missing ones can have any value.

Until the event ends, it can prevent new ones of the same type nearby, even when its rectangle is no longer visible. So with a higher value, EVA can announce attacked harvesters and sensed enemies less often.
