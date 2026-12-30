---
key: Deacc
summary: Speed that smoke or a flame loses in each frame, in leptons per frame.
section: [particle-systems#smoke, particle-systems#flames]
see_also: ["Velocity", "MaxEC", "BehavesLike"]
when_omitted:
  kind: value
  value: "0"
---

Flames slow down until they stop and disappear, after at most `Velocity` / `Deacc` frames. If `Deacc` isn't lower than `Velocity`, they don't fly at all. A negative number makes them accelerate.

Smoke only slows down to about 3 leptons per frame and then rises steadily. If a puff starts slower than that, `Deacc` has no effect on it. Use `2` or less for smoke, or it can stop in the air or sink.
