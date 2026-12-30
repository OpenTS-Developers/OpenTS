---
key: BlockagePathDelay
summary: "How long a unit prefers to wait behind another moving unit before it takes a long detour, in frames."
section: movement-and-terrain#blocked-units
see_also: [PathDelay]
when_omitted:
  kind: value
  value: "60"
---

With a higher value, units queue up behind each other. With a lower one, they spread out more. `0` lets them take a long detour immediately.

The detour can start a little later, because a blocked unit only looks for a new way after each [`PathDelay`](/keys/pathdelay/).
