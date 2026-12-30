---
key: Volume
scope: sounds
label: Sounds
summary: How loud the sound is, from 0 for silent to 1 for full volume. Values above 1 are percentages.
section: sound-effects#new-sounds
see_also: [Priority, MinVolume, VShift, SoundVolume, VoiceVolume]
when_omitted:
  kind: value
  value: "1.0"
---

A sound can't be louder than its file. `1.5` means 1.5%, so the sound is nearly silent, and `50` is the same as `0.5`. Don't write `50%`, or the value is ignored.

`none` doesn't turn off a single sound that an earlier rules file has set, such as [`GenericClick`](/keys/genericclick/). Set a sound with `Volume=0` and a low [`Priority`](/keys/priority/#scope-sounds) there instead.
