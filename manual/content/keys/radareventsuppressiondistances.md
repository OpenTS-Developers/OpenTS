---
key: RadarEventSuppressionDistances
summary: How far apart two radar events of the same type have to be, in cells.
section: radar#radar-events
see_also: [RadarEventDurations]
when_omitted:
  kind: value
  value: ""
  note: The game can crash when a second event of the same type happens.
---

Set all six values, because missing ones can have any value. The values for non-combat, drop zone and base attacked have no effect.

With `0` for a type, none of its events are suppressed. Set at least `1` for the last value, or a sensed enemy creates a new event in every frame. For attacks on the base, set [`SpeakDelay`](/keys/speakdelay/) instead.
