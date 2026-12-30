---
key: Civilian
summary: Marks infantry as civilians for an evacuation by aircraft, which doesn't work.
see_also: [Nominal, Fraidycat, Disguised]
when_omitted:
  kind: value
  value: "no"
---

Leave it out. An aircraft doesn't fly away by itself when infantry with `Civilian=yes` gets in, and the trigger event [Civilians Evacuated](/mapping/events/tevent-evac-civilian/) never happens.

To make infantry run away from danger like civilians, use [`Fraidycat=yes`](/keys/fraidycat/) instead.
