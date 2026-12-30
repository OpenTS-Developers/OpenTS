---
key: CrewEscape
summary: The chance that the crew gets out of a destroyed vehicle, or of an aircraft that is destroyed on the ground, from 0 to 1.
section: destruction-and-debris#vehicle-and-aircraft-crews
see_also: ["system:capture", Crew, CrewCount, Crewed, Passengers, "system:transports"]
when_omitted:
  kind: value
  value: ".5"
---

The crew never gets out if the vehicle or aircraft is destroyed by a [laser fence](/systems/walls-and-gates/#laser-fences), a [firestorm wall](/systems/laser-fences/) or a collapsing bridge, or together with the service depot or refinery where it stands.
