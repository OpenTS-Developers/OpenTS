---
key: Red
summary: Amount of red in the colors of the terrain, where 1 is normal.
section: lighting#map-lighting
see_also: [Green, Blue, IonRed]
when_omitted:
  kind: value
  value: "1"
---

`0` removes red from the terrain, except near lights with a [`LightRedTint`](/keys/lightredtint/). If `Red` is the highest of the three colors, it also sets how bright the terrain is. The value is rounded down to hundredths.
