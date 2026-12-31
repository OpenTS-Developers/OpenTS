---
key: VoiceComment
summary: What infantry says while it is idle, and when it comes out of a building or aircraft.
section: eva-speech#infantry-comments
see_also: [Passengers]
when_omitted:
  kind: value
  value: ""
---

With a chance of about 9%, an idle action plays the first sound, so [`IdleActionFrequency`](/keys/idleactionfrequency/) determines how often you hear it.

If you only want the second sound, set a sound with [`Volume=0`](/keys/volume/#scope-sounds) as the first one. `none` doesn't work, because the game skips it and the second sound becomes the first.

The second sound isn't played for infantry that gets out of a vehicle or lands by parachute or drop pod.
