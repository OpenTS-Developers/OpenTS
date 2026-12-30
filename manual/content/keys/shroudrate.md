---
key: ShroudRate
summary: Time until the shroud grows back by another cell, in minutes at 15 fps.
section: map-visibility#shroud
see_also: [FogRate]
when_omitted:
  kind: value
  value: "4"
---

It only has an effect with [`ShroudGrow=yes`](/keys/shroudgrow/). With `0`, the shroud doesn't grow either. With a negative value, the shroud grows in every frame.
