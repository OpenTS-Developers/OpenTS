---
title: Movies no longer play their sound through DirectSound, and SoundLatency has no effect
category: feature
release: 0.2.0
targets:
- type: format
  id: vqa
  effect: changed
- type: key
  id: SoundLatency
  effect: changed
credit: [ZivDero]
---

The sound of movies now plays through the same audio engine as sound effects and music, and the game doesn't use DirectSound anymore. The picture still follows the sound. If the sound stalls, the picture goes on at normal speed.

[`SoundLatency`](/keys/soundlatency/) in `[Audio]` of `sun.ini`, which corrected the timing of movies for emulated DirectSound drivers, no longer has any effect. The game still reads and saves it.
