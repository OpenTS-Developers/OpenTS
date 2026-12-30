---
key: Priority
scope: sounds
label: Sounds
summary: Determines which sounds play when there are too many at the same time. Sounds with a higher priority win.
section: sound-effects#too-many-sounds
see_also: [Limit, Volume, Channels]
when_omitted:
  kind: value
  value: "10"
---

Set a `Priority` for new sounds that players should hear. The default of `10` is low, so in a large battle, these sounds are the first to go missing if others have a higher one.

You can also write a word: `LOWEST` is `0`, `LOW` is `10`, `NORMAL` is `50`, `HIGH` is `100` and `CRITICAL` is `255`.

It has no effect while a channel is free. A sound from far away can replace a loud one with a lower priority. If the numbers are equal, the volume counts: a new sound replaces one that is more than 10% quieter.
