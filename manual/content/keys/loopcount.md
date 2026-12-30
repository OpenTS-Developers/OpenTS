---
key: LoopCount
summary: How many times the animation plays. -1 repeats it without end.
section: animations#loops
see_also: ["LoopStart", "LoopEnd", "End", "PingPong", "Next", "RandomLoopDelay"]
when_omitted:
  kind: value
  value: "0"
---

`0` and `1` both play it once. The highest number is `254`.

Some animations, such as [fires on buildings](/systems/destruction-and-debris/), already play several times. This number is multiplied by `LoopCount`, so with `2`, they play twice as many times. For [`TreeFire`](/keys/treefire/), use `1`, and the fire burns until the tree is destroyed. With `0` or `-1`, it only plays once.
