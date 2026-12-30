---
key: SpeakDelay
summary: Shortest time until EVA repeats the same warning, in minutes.
section: eva-speech#repeated-warnings
when_omitted:
  kind: value
  value: "2"
---

With `0`, EVA repeats warnings about money, storage and power without a break while the problem lasts. Negative values can crash the game.

With a very high value, she can still say each warning once. To get rid of one completely, [replace its file](/systems/eva-speech/#replacing-messages) with a silent one.
