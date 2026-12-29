---
key: Start
summary: First frame of the SHP file that the animation shows, counted from 0.
section: animations#frames
see_also: ["End", "LoopStart", "LoopEnd", "Reverse", "Next"]
when_omitted:
  kind: value
  value: "0"
---

It works for animations that play forward, and with [`PingPong=yes`](/keys/pingpong/) if `LoopCount` is `0` or `1`. With [`Reverse=yes`](/keys/reverse/), or if the animation is the [`Next`](/keys/next/) of another one, a `Start` above `0` shows the wrong frames.
