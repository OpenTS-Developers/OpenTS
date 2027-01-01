---
key: LoopStart
summary: First frame of the loop, counted from 0.
section: animations#loops
see_also: ["LoopEnd", "LoopCount", "Start", "Reverse"]
when_omitted:
  kind: value
  value: "0"
---

If the animation has a [`Start`](/keys/start/) above `0` and no `LoopStart`, it shows the wrong frames from the second pass on, because each later pass begins at frame `0`.
