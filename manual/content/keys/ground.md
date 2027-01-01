---
key: Ground
summary: Makes the whole map darker by this amount, as a fraction of normal brightness.
section: lighting#map-lighting
see_also: [Level, IonGround]
when_omitted:
  kind: value
  value: "0"
---

`.1` has the same result as an [`Ambient`](/keys/ambient/) that is lower by `.1`. But trigger actions can only change `Ambient`, and events that check the brightness ignore `Ground`. A negative value makes the map brighter.

During an ion storm, [`IonGround`](/keys/ionground/#scope-scenarios) is used instead.
