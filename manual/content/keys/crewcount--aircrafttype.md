---
key: CrewCount
scope: aircrafttype
label: Vehicles and aircraft
summary: How many crew infantry can get out of a destroyed vehicle or grounded aircraft.
section: destruction-and-debris#vehicle-crews
see_also: [Crewed, CrewEscape, Crew, Technician]
when_omitted:
  kind: value
  value: "1"
---

`0` and negative numbers release no crew.

It has no effect on buildings or infantry, or on a stolen vehicle or aircraft.

The game places the crew members one after another and stops at the first one that can't be placed, so fewer than `CrewCount` can get out. Each crew member rolls separately for [`Technician`](/keys/technician/) or [`Crew`](/keys/crew/).
