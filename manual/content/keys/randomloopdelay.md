---
key: RandomLoopDelay
summary: Shortest and longest pause between two passes of a loop, in game frames.
section: animations#loops
see_also: ["LoopCount", "RandomRate", "Rate", "Report"]
when_omitted:
  kind: value
  value: "0,0"
---

After each pause, the [`Report`](/keys/report/#scope-animtype) of the animation is played again.

Don't use negative numbers, or the animation stays invisible and never ends.
