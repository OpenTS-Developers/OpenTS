---
key: RandomRate
summary: Two values for Rate. Each animation gets a random speed between them.
section: animations#speed
see_also: ["Rate", "Normalized", "RandomLoopDelay"]
when_omitted:
  kind: value
  value: "0,0"
  note: The animation uses its `Rate`.
---

If you enter the lower rate first, all animations play at the higher one. Both have to be from `1` to `900`.
