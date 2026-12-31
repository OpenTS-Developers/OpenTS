---
key: Limit
scope: sounds
label: Sounds
summary: How many copies of this sound can play at the same time.
section: sound-effects#too-many-sounds
see_also: [Priority, Control, Channels]
when_omitted:
  kind: value
  value: "3"
---

A copy also counts while it is in a pause that is set with [`Delay`](/keys/delay/), or waits because of `QUEUE` in [`Control`](/keys/control/).
