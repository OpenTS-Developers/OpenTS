---
key: SpotlightLocationRadius
summary: Distance between a building and the light of its spotlight at the start, in leptons.
section: lighting#beam-movement
see_also: [SpotlightMovementRadius, SpotlightRadius, HasSpotlight]
when_omitted:
  kind: value
  value: "1000"
---

:::danger
Set `SpotlightMovementRadius` at least 10 leptons higher than `SpotlightLocationRadius`, or the game can crash.
:::

This is also the radius of the circle if the spotlight [circles](/reference/enums/spotlight-behavior/) around the building.
