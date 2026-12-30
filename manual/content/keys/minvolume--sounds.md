---
key: MinVolume
scope: sounds
label: Sounds
summary: The lowest volume of a sound that can be heard on the whole map, as a share of its Volume.
section: sound-effects#distance
see_also: [Volume, Range, Type]
when_omitted:
  kind: value
  value: "0"
---

It only works with `GLOBAL` in [`Type`](/keys/type/#scope-sounds), and has to be at least `0.05`. With a lower value, the sound is still silent when it is far away.

With `MinVolume=0.3`, the sound never gets quieter than 30% of its [`Volume`](/keys/volume/#scope-sounds). Values above `1` are percentages, so `30` is the same.
