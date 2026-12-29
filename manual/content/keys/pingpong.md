---
key: PingPong
summary: Plays the animation back and forth without end.
section: animations#playing-backward
see_also: ["LoopCount", "LoopEnd", "End", "Reverse", "Start"]
when_omitted:
  kind: value
  value: "no"
---

Without `End`, the animation disappears for a moment each time it turns around.

To use only some of the frames, set [`Start`](/keys/start/) as well. For the 10 frames from 10 to 19, that is `Start=10` and `End=9`.

If you set a [`LoopCount`](/keys/loopcount/) other than `0` or `1`, the animation turns around at `LoopEnd` instead of `End`, and with a `Start` above `0` it disappears after a while.
