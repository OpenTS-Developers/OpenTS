---
key: Translucent
scope: animtype
label: Animations
summary: Makes the animation more and more translucent as it plays.
section: animations#translucency
see_also: ["Translucency", "TranslucencyDetailLevel", "End"]
when_omitted:
  kind: value
  value: "no"
---

It gets more translucent after 20%, 40% and 60% of the frames in [`End`](/keys/end/). An endless loop of only the first frames never gets to the later steps, and one of all frames becomes solid again with each pass.

With [`Reverse=yes`](/keys/reverse/), the animation fades in instead.
