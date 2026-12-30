---
key: PathDelay
summary: "How long a blocked unit waits before it looks for a way again, in minutes at 15 fps."
section: movement-and-terrain#blocked-units
see_also: [BlockagePathDelay]
when_omitted:
  kind: value
  value: ".016"
---

With `0`, it doesn't wait. A new order always works immediately.

This is mostly for units behind another moving unit. A unit that has no way to its destination normally drops the order instead of trying again.
