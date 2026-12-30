---
key: C4Delay
summary: Time until a demolition charge explodes, in minutes at 15 fps.
section: capture#demolition-charges
when_omitted:
  kind: value
  value: ".03"
---

The building flashes for the first half of this time. With `0`, it explodes immediately.

A second charge on the same building restarts the timer, so more infantry doesn't blow it up any faster.
