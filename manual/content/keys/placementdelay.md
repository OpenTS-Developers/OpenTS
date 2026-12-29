---
key: PlacementDelay
summary: How long the AI waits before it tries again to place a blocked building, in minutes at 15 fps.
section: ai-base-building#placement
see_also: ["AISharedQueues"]
when_omitted:
  kind: value
  value: ".05"
---

It also applies to units of the AI that are finished but can't leave their factory. For players, the factory tries again every frame.

With `0`, or a value of less than one frame, the AI doesn't wait: it cancels the blocked building or unit and gets the credits back.

If the AI finds no place for a [naval yard](/systems/ai-base-building/#naval-yards), it looks again after the same time.
