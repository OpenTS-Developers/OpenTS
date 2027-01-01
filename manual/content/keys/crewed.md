---
key: Crewed
summary: Lets infantry get out when a vehicle, aircraft or building is destroyed, or a building is sold.
section: destruction-and-debris#survivors
see_also: ["system:capture", CrewCount, CrewEscape, Passengers, "system:transports"]
when_omitted:
  kind: value
  value: "no"
---

It has no effect on infantry, or on aircraft that are destroyed in the air.

Vehicles, buildings and landed aircraft with `Crewed=yes` that are killed by [gas](/systems/particle-systems/#gas) normally turn into a [visceroid](/systems/tiberium/#visceroids).

A building that undeploys releases nobody. For example, no infantry gets out when a Construction Yard undeploys into an MCV.
