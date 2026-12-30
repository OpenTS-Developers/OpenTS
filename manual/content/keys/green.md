---
key: Green
summary: Amount of green in the colors of the terrain, where 1 is normal.
section: lighting#map-lighting
see_also: [Red, Blue, IonGreen]
when_omitted:
  kind: value
  value: "1"
---

`0` removes green from the terrain, except near lights with a [`LightGreenTint`](/keys/lightgreentint/). If `Green` is the highest of the three colors, it also sets how bright the terrain is. The value is rounded down to hundredths.
