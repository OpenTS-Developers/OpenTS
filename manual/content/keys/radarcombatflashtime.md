---
key: RadarCombatFlashTime
summary: How long a player's unit or building flashes on the radar after it takes damage, in frames.
section: radar#damage-flash
see_also: [FlashFrameTime]
when_omitted:
  kind: value
  value: "21"
---

New damage starts the time again. If the value is less than 3 times as high as [`FlashFrameTime`](/keys/flashframetime/), there may be no flash.
