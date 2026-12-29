---
key: Reverse
summary: Plays the animation backward.
section: animations#playing-backward
see_also: ["LoopEnd", "Start", "LoopCount", "PingPong"]
when_omitted:
  kind: value
  value: "no"
---

It begins with the frame in [`LoopEnd`](/keys/loopend/) and ends with frame `1`. Frame `0` isn't shown. Without `LoopEnd`, the animation is invisible at the beginning.

Don't combine it with [`Next`](/keys/next/).
