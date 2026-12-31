---
key: BuildupTime
summary: Length of the construction animation of all buildings, in minutes at 15 fps.
section: building-animations#construction-animation
see_also: ["system:production"]
when_omitted:
  kind: value
  value: ".05"
---

If a buildup has more images than `BuildupTime` × 900, it isn't played, and the building is finished immediately. With the default, the limit is 45 images. `0` turns off all construction animations.

Each image is shown for a whole number of game frames, rounded down, so the animation can be shorter than this: with the default, 30 images take about 30 frames instead of 45.
