---
key: FiringSyncFrame2
summary: The point in the firing animation at which a vehicle fires the second shot of a burst.
section: weapons#firing-animation
see_also: ["FiringSyncFrame1", "FiringFrames", "Burst"]
when_omitted:
  kind: value
  value: "-1"
---

If the value isn't lower than [`FiringSyncFrame1`](/keys/firingsyncframe1/), the second shot is only fired the next time the animation plays. If `FiringSyncFrame2` is too high for [`FiringFrames`](/keys/firingframes/), the vehicle stops firing after the first shot.

With `FiringSyncFrame2`, [`BurstDelay0`](/keys/burstdelay0/) normally has no effect. You can't set a frame for the third and later shots of the burst. They use their normal delays.
