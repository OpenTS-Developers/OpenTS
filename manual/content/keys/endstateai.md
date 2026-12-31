---
key: EndStateAI
summary: Frame at which the animation of the particle ends, normally the number of frames.
section: particle-systems#animation
see_also: ["StartStateAI", "StateAIAdvance", "DeleteOnStateLimit", "FinalDamageState"]
when_omitted:
  kind: value
  value: "0"
---

Always set it. With the default of `0`, smoke and flames only show their first frame. Gas plays on past the end of its image and becomes invisible, but still does damage.

For smoke without [`DeleteOnStateLimit=yes`](/keys/deleteonstatelimit/), set it one lower than the number of frames. This smoke stops at the frame `EndStateAI`. Frames are counted from `0`, so an image with 20 frames has no frame `20`. The smoke would become invisible.
