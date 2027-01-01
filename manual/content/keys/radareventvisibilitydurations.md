---
key: RadarEventVisibilityDurations
summary: How long the rectangle of each type of radar event stays visible after it has closed in, in frames.
section: radar#radar-events
see_also: [RadarEventDurations]
when_omitted:
  kind: value
  value: ""
  note: The game can crash at the first radar event.
---

Set all six values, because missing ones can have any value.

Don't set a value higher than the one for the same event in [`RadarEventDurations`](/keys/radareventdurations/), or the rectangle can stay on the radar after the event has ended.
