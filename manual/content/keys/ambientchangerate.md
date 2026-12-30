---
key: AmbientChangeRate
summary: Time between two steps when the brightness of the map changes, in minutes at 15 fps.
section: lighting#changes-during-a-mission
see_also: [AmbientChangeStep, Ambient, IonAmbient]
when_omitted:
  kind: value
  value: ".2"
---

With `0`, neither a trigger nor an [ion storm](/systems/ion-storms/#lighting) can change the brightness. To change it in a single step, set a high [`AmbientChangeStep`](/keys/ambientchangestep/) instead.
