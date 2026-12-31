---
key: Level
scope: scenarios-2
label: Map brightness
summary: How much brighter the map gets with each height level, as a fraction of normal brightness.
section: lighting#map-lighting
see_also: [Ground, IonLevel]
when_omitted:
  kind: value
  value: "0"
---

With `.01`, a hill that is 4 levels high is brighter by `.04`. A negative value makes high ground darker. Values between `-.001` and `.001` have no effect.

For aircraft in the air, this value is also added for every 2 height levels that they fly above the ground.
