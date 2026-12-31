---
key: HoverPad
summary: Makes a building come with a free aircraft.
section: aircraft-operations#free-aircraft
see_also: [PadAircraft, SeparateAircraft, Helipad, AIIonCannonHelipadValue]
when_omitted:
  kind: value
  value: "no"
---

It doesn't let aircraft land on the building. Without [`Helipad=yes`](/keys/helipad/), the free aircraft can't come back, unless the building is a service depot.

If the [`FreeUnit`](/keys/freeunit/) of the building is an aircraft, the owner only gets that one.
