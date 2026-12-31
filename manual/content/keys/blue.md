---
key: Blue
summary: Amount of blue in the colors of the terrain, where 1 is normal.
section: lighting#map-lighting
see_also: [Red, Green, IonBlue]
when_omitted:
  kind: value
  value: "1"
---

`0` removes blue from the terrain, except near lights with a [`LightBlueTint`](/keys/lightbluetint/). If `Blue` is the highest of the three colors, it also sets how bright the terrain is. The value is rounded down to hundredths.
