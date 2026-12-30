---
key: Range
scope: sounds
label: Sounds
summary: How far away the sound can be heard, in cells. It gets quieter with distance.
section: sound-effects#distance
see_also: [Type, MinVolume, Volume]
when_omitted:
  kind: value
  value: "28"
---

`0` works like `1`. For a sound that can be heard on the whole map, use `GLOBAL` in [`Type`](/keys/type/#scope-sounds) and a [`MinVolume`](/keys/minvolume/) instead.
