---
key: Decay
scope: sounds
label: Sounds
summary: How many of the last samples are only played at the end of the sound.
section: sound-effects#attack-and-decay
see_also: [Attack, Sounds, Control]
when_omitted:
  kind: context-dependent
  note: "`1` with `DECAY` in [`Control`](/keys/control/), otherwise `0`."
---

You only need this for more than one decay sample. With `Decay=2`, `DECAY` in [`Control`](/keys/control/) isn't necessary.
