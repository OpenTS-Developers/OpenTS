---
key: FiringFrames
summary: The number of frames in the firing animation of an SHP vehicle, for each facing.
section: unit-artwork#shp-vehicles
see_also: ["StartFiringFrame", "FiringSyncFrame1", "FiringSyncFrame2", "StandingFrames", "Facings"]
when_omitted:
  kind: value
  value: "0"
---

The animation plays backward, from the last frame to the first, and shows each frame for two game frames. While the vehicle drives, it shows the walking animation instead.

The vehicle normally fires when the animation starts. To fire at a certain frame, set [`FiringSyncFrame1`](/keys/firingsyncframe1/).

Values above `127` don't work.
