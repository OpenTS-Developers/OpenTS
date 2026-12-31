---
key: SpotlightMovementRadius
summary: Distance from a building to the center of its spotlight's arc behind it, in leptons. Also how far the spotlight follows a unit.
section: lighting#beam-movement
see_also: [SpotlightLocationRadius, SpotlightRadius, HasSpotlight]
when_omitted:
  kind: value
  value: "2000"
---

:::danger
Set `SpotlightMovementRadius` at least 10 leptons higher than `SpotlightLocationRadius`, or the game can crash.
:::

A spotlight that [follows](/reference/enums/spotlight-behavior/) a unit goes back to sweeping when the unit is this far away from the building.
