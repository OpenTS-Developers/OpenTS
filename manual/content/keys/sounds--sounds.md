---
key: Sounds
scope: sounds
label: Sounds
summary: The audio files of the sound, without their extension.
section: [sound-effects#new-sounds, sound-effects#several-samples]
see_also: [Attack, Decay, Control]
when_omitted:
  kind: computed
  note: The file with the name of the sound.
---

If there are several files, only the first one is played unless [`Control`](/keys/control/) has `RANDOM`, `SEQUENTIAL` or `ALL`, or some are for [attack or decay](/systems/sound-effects/#attack-and-decay).

File names can't contain spaces or commas, because these separate two names, and can have at most 31 characters. A sound can have up to 32 files.

If one of several files is missing, another one is usually played instead.
