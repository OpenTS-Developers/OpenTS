---
key: Ambient
summary: Brightness of the map, where 1 is normal.
section: lighting#map-lighting
see_also: [IonAmbient, AmbientChangeRate, AmbientChangeStep]
when_omitted:
  kind: value
  value: "1"
---

With `0`, the terrain is black, unless [building lights](/systems/lighting/#building-lights), [`Level`](/keys/level/#scope-scenarios-2) or a negative [`Ground`](/keys/ground/) make it brighter. The value is rounded down to hundredths.
