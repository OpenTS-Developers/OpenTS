---
key: LightVisibility
summary: Radius of the light around a building, in leptons.
section: lighting#building-lights
see_also: [LightIntensity, LightRedTint, LightGreenTint, LightBlueTint]
when_omitted:
  kind: value
  value: "5000"
---

A cell is 256 leptons wide. With `0`, a building with a light can crash the game. If the radius is much smaller than a cell, the light can be invisible.

With a higher value, the light also fades out more slowly, so the cells around the building get more of it.
