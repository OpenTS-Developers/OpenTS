---
key: IRepairRate
summary: Time between two healing steps in a hospital, in minutes at 15 fps. Also affects how long a promotion in an armory takes.
section: [repair#hospitals, repair#armories]
when_omitted:
  kind: value
  value: ".016"
---

With `0` or a negative number, a hospital heals one step in every frame.

A promotion in an armory takes `IRepairRate` × 900 steps, rounded up. The [`Rate`](/keys/rate/#scope-mission-behavior) in `[Repair]` is the time between two of them. With the defaults, that is 15 steps of 14 frames, so 210 frames.
