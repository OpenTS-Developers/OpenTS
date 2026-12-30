---
key: AmbientChangeStep
summary: How much the brightness of the map changes with each step, as a fraction of normal brightness.
section: lighting#changes-during-a-mission
see_also: [AmbientChangeRate, Ambient, IonAmbient]
when_omitted:
  kind: value
  value: ".1"
---

With a value below `.01`, the map never gets the new brightness. With `2`, the brightness normally changes in a single step.
