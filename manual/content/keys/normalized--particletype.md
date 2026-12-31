---
key: Normalized
scope: particletype
label: Particles
summary: Fits the animation of a flame to the distance of its target.
section: particle-systems#flames
see_also: ["StateAIAdvance", "FinalDamageState"]
when_omitted:
  kind: value
  value: "no"
---

The game then calculates how long each frame is shown and ignores [`StateAIAdvance`](/keys/stateaiadvance/). It doesn't take [`Deacc`](/keys/deacc/) into account, so a flame that slows down a lot gets to [`FinalDamageState`](/keys/finaldamagestate/) before it is at the target.

Don't use it for very slow flames with only a few frames. If a single frame would have to be shown for more than about 125 game frames, the animation plays at the wrong speed or the game crashes.
