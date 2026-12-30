---
key: FogRate
summary: Time until the fog of war comes back by another cell, in minutes at 15 fps.
section: map-visibility#fog-of-war
see_also: [ShroudRate]
when_omitted:
  kind: value
  value: ".05"
---

With `0`, the fog doesn't come back by itself. With a negative value, it comes back by 1 cell in every frame.
