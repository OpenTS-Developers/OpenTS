---
key: Crewed
summary: Allows a structure, vehicle or stationary aircraft of the type to release surviving infantry when it is destroyed, or when a structure is sold.
see_also: ["system:capture", CrewEscape, Passengers, "system:transports"]
when_omitted:
  kind: value
  value: "no"
---

A structure releases survivors when it is destroyed or sold only if its type is `Crewed=yes`. Without it, the structure releases none, whatever [`SurvivorRate`](/keys/survivorrate/) and [`SurvivorDivisor`](/keys/survivordivisor/) work out to. [Survivors](/systems/capture/#survivors) covers the count and the odds for each cell.

A destroyed vehicle or a stationary aircraft on the ground can release crew only if its type is `Crewed=yes`. [`CrewEscape`](/keys/crewescape/) sets the chance, and [`CrewCount`](/keys/crewcount/) sets the number of crew members after that roll succeeds. A vehicle or aircraft with passengers that escape does not also release crew.

A vehicle or grounded aircraft stolen by an infantryman, through either theft feature, does not use the key. When it is destroyed on the ground and no passenger escapes, [the thief steps back out](/systems/capture/#stealing-a-vehicle) with no crew-escape roll. A stolen aircraft destroyed in the air does not return its thief.

An InfantryType accepts the key, but it has no effect.
