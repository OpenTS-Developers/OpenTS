---
key: AnimIdle
summary: "Frames of a building's main image that are normally shown: first frame, count, and game frames for each."
section: building-animations#animated-main-image
see_also: ["AnimActive", "AnimAux1", "AnimAux2", "ConditionYellow"]
when_omitted:
  kind: value
  value: "0,1,0"
---

With more than one frame, a damaged building shows the same animation, only shifted by one frame, so it hardly looks damaged.

On a building with a turret or [`ChargeAnim=yes`](/keys/chargeanim/), set the delay to `0`. With a higher one, the animation doesn't repeat, and the building ends up showing a shadow frame.
