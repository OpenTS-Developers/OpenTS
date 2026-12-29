---
key: Attack
scope: sounds
label: Sounds
summary: How many of the first samples are only played at the beginning of the sound.
section: sound-effects#attack-and-decay
see_also: [Decay, Sounds, Control]
when_omitted:
  kind: context-dependent
  note: "`1` with `ATTACK` in [`Control`](/keys/control/), otherwise `0`."
---

You only need this for more than one attack sample. With `Attack=2`, `ATTACK` in [`Control`](/keys/control/) isn't necessary.
