---
key: End
summary: Number of frames that the animation plays, counted from Start.
section: animations#frames
see_also: ["Start", "LoopEnd", "LoopCount", "Next", "Rate"]
when_omitted:
  kind: computed
  note: All frames of the SHP file.
---

If `Start` is above `0` and `End` isn't set, the animation continues after the last frame of the file and is invisible until it ends.
