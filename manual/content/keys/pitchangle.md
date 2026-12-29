---
key: PitchAngle
summary: How far an aircraft lowers its nose in flight, or a dropship raises it before landing, in degrees.
section: [aircraft-operations#flying, aircraft-operations#dropships]
see_also: ["PitchSpeed", "RollAngle", "IsDropship"]
when_omitted:
  kind: value
  value: "20"
---

With `0`, the nose stays level. A negative value turns it the other way.

A dropship levels out slowly after it has touched down and only unloads after that, so a high value delays unloading.
