---
key: StandingFrames
summary: The number of frames that an SHP vehicle has for standing still, for each facing.
section: unit-artwork#shp-vehicles
see_also: ["StartStandFrame", "WalkFrames", "FiringFrames", "Facings"]
when_omitted:
  kind: computed
  note: "`1` if `FiringFrames` is above `0`, otherwise `0`."
---

If the vehicle has firing frames but no standing frames, set `StandingFrames=0`.

There is no animation for standing vehicles. With a value above `1`, the additional frames have to be in the file, but they are never shown.
