---
key: SpotlightRadius
summary: How close a unit has to be to the light of a spotlight to set off a trigger, in leptons.
section: lighting#spotlight-triggers
see_also: [SpotlightLocationRadius, SpotlightMovementRadius, HasSpotlight, "system:power"]
when_omitted:
  kind: value
  value: "175"
---

The game adds 30 leptons to this value. The key also changes the width of the beam, but not the size of the bright circle on the ground.

The distance at which a unit is found gets larger when the light is further away from the building than [`SpotlightLocationRadius`](/keys/spotlightlocationradius/). Only units in the cell of the light and the 8 cells around it can be found, even with a very high value.
